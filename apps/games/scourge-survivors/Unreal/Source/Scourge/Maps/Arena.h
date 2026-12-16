#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace ashgate {
struct Vec {
    float x = 0, y = 0;
    Vec operator+(Vec v) const { return {x + v.x, y + v.y}; }
    Vec operator-(Vec v) const { return {x - v.x, y - v.y}; }
    Vec operator*(float s) const { return {x * s, y * s}; }
    float length() const { return std::sqrt(x * x + y * y); }
    Vec unit() const { return *this * (1.f / std::max(.0001f, length())); }
    Vec right() const { return {y, -x}; }
    float dot(Vec v) const { return x * v.x + y * v.y; }
};
inline Vec heading(float a) {
    return {std::sin(a), std::cos(a)};
}

namespace maps {
struct Rect {
    float left, bottom, right, top;
    bool contains(Vec p) const {
        return p.x > left && p.x < right && p.y > bottom && p.y < top;
    }
    constexpr Rect grow(float r) const { return {left - r, bottom - r, right + r, top + r}; }
    constexpr Vec south() const { return {(left + right) * .5f, bottom}; }
    constexpr Vec north() const { return {(left + right) * .5f, top}; }
};
struct Block {
    Rect box;
    float base, height;
};
struct Gate {
    Vec center, inward;
    // Slot 0 is the door centre, -1 and +1 are paired arrivals.
    constexpr Vec spawn(int slot = 0) const {
        float offset = slot * .6f;
        return {center.x + inward.y * offset, center.y - inward.x * offset};
    }
};
enum GateId { North, East, South, West };

// North-rising wedges terminate flush with the gallery. Their solid piers
// continue under it, leaving the span between them open on the lower floor.
struct Arena {
    float floorHalfSize, bounds;
    Vec start, lane;
    std::array<Block, 2> cover;
    Block gallery;
    std::array<Rect, 2> ramps;
    float gapLeft, gapRight;
    std::array<Gate, 4> gates;

    constexpr float deck() const { return gallery.base + gallery.height; }
    constexpr Block pier(int i) const {
        auto r = ramps[i];
        return {{r.left, r.top, r.right, gallery.box.top}, 0, gallery.base};
    }
    constexpr float slope(Rect r, float y) const { return deck() * (y - r.bottom) / (r.top - r.bottom); }
    constexpr std::array<Block, 5> rails() const {
        auto g = gallery.box;
        return {{{{g.left, g.top, g.right, g.top + .1f}, deck(), .88f},
                 {{g.left - .1f, g.bottom, g.left, g.top}, deck(), .88f},
                 {{g.right, g.bottom, g.right + .1f, g.top}, deck(), .88f},
                 {{ramps[0].right, g.bottom - .1f, gapLeft, g.bottom}, deck(), .88f},
                 {{gapRight, g.bottom - .1f, ramps[1].left, g.bottom}, deck(), .88f}}};
    }
};

inline constexpr Arena foundryMap{
    12.5f, 11, {0, -4}, {0, -.5f},
    {{{{-4.4f, -1, -2.6f, 2}, 0, 4.4f}, {{3, -.3f, 4.6f, 2.1f}, 0, 3.8f}}},
    {{-7.75f, 5.6f, 7.75f, 7.7f}, 2.64f, .16f},
    {{{-7.75f, -4.5f, -5.5f, 5.6f}, {5.8f, 1, 7.75f, 5.6f}}},
    -1.6f, 1.6f,
    {{{{0, 10.75f}, {0, -1}}, {{10.75f, 0}, {-1, 0}},
      {{0, -10.75f}, {0, 1}}, {{-10.75f, 0}, {1, 0}}}}};

struct Location {
    Vec xy;
    float z;
};

// Clip the same segment interval against all half-spaces of a convex solid.
struct Interval {
    float begin = 0, end = 1;
    bool clip(float a, float b, float low, float high) {
        if (a == b)
            return a >= low && a <= high;
        float t = (low - a) / (b - a), u = (high - a) / (b - a);
        begin = std::max(begin, std::min(t, u));
        end = std::min(end, std::max(t, u));
        return begin <= end;
    }
    bool clip(Vec a, Vec b, Rect r) {
        return clip(a.x, b.x, r.left, r.right) && clip(a.y, b.y, r.bottom, r.top);
    }
};
inline bool clearLine(Location a, Location b, const Arena &map = foundryMap) {
    auto hits = [&](Block block) {
        Interval t;
        return t.clip(a.z, b.z, block.base, block.base + block.height) && t.clip(a.xy, b.xy, block.box);
    };
    if (std::min(a.z, b.z) < 0 || hits(map.gallery))
        return false;
    for (auto block : map.cover)
        if (hits(block))
            return false;
    for (auto rail : map.rails())
        if (hits(rail))
            return false;
    for (int i = 0; i < 2; ++i) {
        Rect r = map.ramps[i];
        Interval t;
        if (hits(map.pier(i)) ||
            (t.clip(a.xy, b.xy, r) && t.clip(a.z - map.slope(r, a.xy.y),
                                             b.z - map.slope(r, b.xy.y), -map.deck(), 0)))
            return false;
    }
    return true;
}
} // namespace maps
} // namespace ashgate
