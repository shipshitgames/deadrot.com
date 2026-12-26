#include <metal_stdlib>
#include <SwiftUI/SwiftUI_Metal.h>
using namespace metal;

// Distances are in art widths, so the 2:3 art spans 0...1 by 0...1.5.
// Each effect is 16 floats; see PageArt.swift for the layout.
constant int stride = 16;

static float hash(float2 p) {
    return fract(sin(dot(p, float2(127.1, 311.7))) * 43758.5453);
}

static float noise(float2 p) {
    float2 i = floor(p), f = fract(p);
    f = f * f * (3 - 2 * f);
    return mix(mix(hash(i), hash(i + float2(1, 0)), f.x),
               mix(hash(i + float2(0, 1)), hash(i + float2(1, 1)), f.x), f.y);
}

static float behind(device const float *e, float depth) {
    return 1 - smoothstep(e[9] - 0.03, e[9] + 0.03, depth);
}

static float before(device const float *e, float depth) {
    return smoothstep(e[10] - 0.03, e[10] + 0.03, depth);
}

static float reach(device const float *e, float2 p, float depth) {
    float2 d = p - float2(e[1], e[2]);
    d = float2(d.x * e[5] + d.y * e[6], d.y * e[5] - d.x * e[6]) / float2(e[3], e[4]);
    float r = e[8] > 0.5 ? max(abs(d.x), abs(d.y)) : length(d);
    if (r >= 1) return 0;
    float inside = 1 - smoothstep(1 - e[7], 1.0, r);
    // A slide checks `near` itself, where it knows what moves in.
    return inside * behind(e, depth) * (e[0] < 0.5 ? 1 : before(e, depth));
}

[[ stitchable ]] half4 pageArt(float2 position, SwiftUI::Layer layer, float2 size, float time,
                               float3 camera, float2 tilt, texture2d<half> depthMap,
                               device const float *effects, int floats) {
    constexpr sampler linear(filter::linear, address::clamp_to_edge);
    float width = size.x;
    float2 extent = float2(1, size.y / size.x);
    float2 middle = extent * 0.5;
    float2 base = (position / width - middle) / camera.x + middle + camera.yz;

    // Slide near and far apart.
    float depth = depthMap.sample(linear, base / extent).r;
    float2 p = base - tilt * (depth - 0.3);
    depth = depthMap.sample(linear, p / extent).r;
    p = base - tilt * (depth - 0.3);

    float2 flow = 0;
    for (int i = 0; i + stride <= floats; i += stride) {
        device const float *e = effects + i;
        int kind = int(e[0]);
        if (kind == 4) continue;
        float m = reach(e, p, depth);
        if (m <= 0) continue;
        if (kind == 0) {
            // Never drag in something that stands in front of what moves.
            float2 slide = m * float2(e[11], e[12]);
            float source = depthMap.sample(linear, (p - slide) / extent).r;
            // A near object covers what it slides over, and its surroundings close in behind it.
            p -= slide * behind(e, source) * max(before(e, depth), before(e, source));
        } else if (kind == 1) {
            float2 d = p - float2(e[12], e[13]);
            float c = cos(e[11] * m), s = sin(e[11] * m);
            p = float2(e[12], e[13]) + float2(d.x * c + d.y * s, d.y * c - d.x * s);
        } else if (kind == 2) {
            p -= m * (p - float2(e[1], e[2])) * e[11] / (1 + e[11]);
        } else if (kind == 3) {
            float2 drift = float2(noise(p * 14 + time * 0.5), noise(p * 14 + 30 - time * 0.4)) - 0.5;
            flow += m * (float2(e[11], e[12]) + drift * length(float2(e[11], e[12])));
        } else if (kind == 5) {
            p -= m * float2(e[11], e[12]) * sin((p.x + p.y) * 40 - time * e[13]);
        }
    }

    half4 color;
    if (length_squared(flow) > 0) {
        // Two overlapping loops hide each other's restart.
        const float loop = 2.4;
        float a = fract(time / loop), b = fract(time / loop + 0.5);
        half4 first = layer.sample((p - flow * loop * (a - 0.5)) * width);
        half4 second = layer.sample((p - flow * loop * (b - 0.5)) * width);
        half4 moving = mix(first, second, half(abs(2 * a - 1)));
        // Fade in from the still picture so a page opens exactly as drawn.
        color = mix(layer.sample(p * width), moving, half(smoothstep(0.0, 1.5, time)));
    } else {
        color = layer.sample(p * width);
    }

    half glow = smoothstep(0.12h, 0.6h, max(color.r, max(color.g, color.b)));
    for (int i = 0; i + stride <= floats; i += stride) {
        device const float *e = effects + i;
        if (int(e[0]) != 4) continue;
        half m = half(reach(e, p, depth));
        if (m <= 0) continue;
        half weight = e[11] > 0 ? glow : 1.0h;
        color.rgb *= max(0.0h, 1 + m * half(e[11]) * weight);
        color.rgb += m * half3(e[12], e[13], e[14]) * (0.15h * color.a + glow);
    }
    // Lettering and cutouts are clear around their shapes, and must stay so.
    return half4(clamp(color.rgb, 0.0h, color.a), color.a);
}
