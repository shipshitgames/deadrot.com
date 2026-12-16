#pragma once
#include "Arena.h"

namespace ashgate::maps {
inline constexpr float radius = .3f;
// Animated preview tendrils can sweep 2.85 m from the Crown at slab
// height. Include the rail thickness and a little clearance for the swing.
inline constexpr float crownMargin = 3;
inline constexpr int ground = -1, gallery = 2;
inline int surface(Vec p, float feet, const Arena &map = foundryMap) {
    if (feet <= 0)
        return ground;
    if (p.y >= map.gallery.box.bottom)
        return gallery;
    return p.x < map.ramps[0].right ? 0 : 1;
}

struct Walls {
    std::array<Rect, 5> boxes{};
    int count = 0;
    constexpr Walls(const Arena &map, bool crown) {
        for (auto block : map.cover)
            boxes[count++] = block.box.grow(radius);
        for (auto r : map.ramps)
            boxes[count++] = {r.left - radius, r.bottom, r.right + radius, map.gallery.box.top + radius};
        if (crown)
            boxes[count++] = map.gallery.box.grow(crownMargin);
    }
    // Resolve the axes separately to retain the tangent component on contact.
    Vec slide(Vec p, Vec d, float bounds) const {
        Vec q{std::clamp(p.x + d.x, -bounds, bounds), std::clamp(p.y + d.y, -bounds, bounds)};
        for (int i = 0; i < count; ++i) {
            Rect r = boxes[i];
            if (r.contains({q.x, p.y}))
                q.x = d.x > 0 ? r.left : r.right;
        }
        for (int i = 0; i < count; ++i) {
            Rect r = boxes[i];
            if (r.contains(q))
                q.y = d.y > 0 ? r.bottom : r.top;
        }
        return q;
    }
};

inline bool mouth(Rect r, float x) {
    return x >= r.left + radius && x <= r.right - radius;
}

inline int opening(const Arena &map, float x) {
    for (int i = 0; i < 2; ++i)
        if (mouth(map.ramps[i], x))
            return i;
    return x >= map.gapLeft + radius && x <= map.gapRight - radius ? 2 : -1;
}

// One fixed step, including any crowd push. A null fall speed keeps Hosts
// on the gallery at the jump gap. Feet distinguish the two overlapping floors.
inline void walk(Vec &p, float &feet, Vec d, bool crown, float *fallSpeed = nullptr,
                 const Arena &map = foundryMap) {
    auto g = map.gallery.box;
    int floor = surface(p, feet, map);
    if (fallSpeed && *fallSpeed > 0) {
        *fallSpeed += 18.f / 60;
        feet = std::max(0.f, feet - *fallSpeed / 60);
        if (!feet)
            *fallSpeed = 0;
        // Don't reverse through the slab or drift into a pier in mid-air.
        p = Walls(map, false).slide(p, d, map.bounds);
        p.y = std::min(p.y, g.bottom - .001f);
        return;
    }
    if (floor == ground) {
        Vec q = Walls(map, crown).slide(p, d, map.bounds);
        for (auto r : map.ramps)
            if (mouth(r, q.x) && p.y <= r.bottom && p.y + d.y > r.bottom) {
                q.y = p.y + d.y;
                feet = map.slope(r, q.y);
            }
        p = q;
        return;
    }
    if (floor == gallery) {
        float x = std::clamp(p.x + d.x, g.left + radius, g.right - radius);
        if (p.y >= g.bottom + radius || opening(map, x) >= 0)
            p.x = x;
        int exit = opening(map, p.x);
        p.y = std::min(p.y + d.y, g.top - radius);
        if (exit < 0)
            p.y = std::max(p.y, g.bottom + radius);
        else if (p.y < g.bottom) {
            if (exit < 2)
                feet = map.slope(map.ramps[exit], p.y);
            else if (fallSpeed)
                *fallSpeed = 1;
            else
                p.y = g.bottom;
        }
        return;
    }
    auto r = map.ramps[floor];
    p.x = std::clamp(p.x + d.x, r.left + radius, r.right - radius);
    p.y += d.y;
    feet = p.y <= r.bottom ? 0 : p.y >= r.top ? map.deck() : map.slope(r, p.y);
}
} // namespace ashgate::maps
