#pragma once
#include "Traversal.h"

namespace ashgate::maps {
// A corner graph for each headroom class. The open gallery and the two
// ramps are convex, so only the lower floor needs obstacle routing.
struct Route {
    Vec next;
    float distance;
};
class Routes {
    static constexpr int limit = 20;
    Walls walls;
    int count = 0;
    Vec nodes[limit]{};
    float distance[limit][limit]{};

    bool visible(Vec a, Vec b) const {
        for (int i = 0; i < walls.count; ++i)
            if (Interval{}.clip(a, b, walls.boxes[i].grow(-.0001f)))
                return false;
        return true;
    }

  public:
    Routes(const Arena &map, bool crown) : walls(map, crown) {
        for (int i = 0; i < walls.count; ++i) {
            auto r = walls.boxes[i].grow(.06f);
            for (float x : {r.left, r.right})
                for (float y : {r.bottom, r.top})
                    if (visible({x, y}, {x, y}))
                        nodes[count++] = {x, y};
        }
        for (int i = 0; i < count; ++i)
            for (int j = 0; j < count; ++j)
                distance[i][j] = visible(nodes[i], nodes[j]) ? (nodes[i] - nodes[j]).length() : 1000;
        for (int k = 0; k < count; ++k)
            for (int i = 0; i < count; ++i)
                for (int j = 0; j < count; ++j)
                    distance[i][j] = std::min(distance[i][j], distance[i][k] + distance[k][j]);
    }
    Route path(Vec from, Vec to) const {
        if (visible(from, to))
            return {to, (from - to).length()};
        float tail[limit];
        for (int i = 0; i < count; ++i)
            tail[i] = visible(nodes[i], to) ? (nodes[i] - to).length() : 1000;
        Route best{to, 1000};
        for (int i = 0; i < count; ++i) {
            if ((nodes[i] - from).length() < .045f || !visible(from, nodes[i]))
                continue;
            float cost = 1000;
            for (int j = 0; j < count; ++j)
                cost = std::min(cost, distance[i][j] + tail[j]);
            cost += (nodes[i] - from).length();
            if (cost < best.distance)
                best = {nodes[i], cost};
        }
        return best;
    }
};

// The Crown can reach in from either lip but cannot fit under the slab.
// Use the nearest open face of the span, never a point inside a pier.
inline Vec crownGoal(Vec p, const Arena &map = foundryMap) {
    auto g = map.gallery.box.grow(crownMargin);
    if (!g.contains(p))
        return p;
    if (p.x <= map.gallery.box.left - radius)
        return {g.left, p.y};
    if (p.x >= map.gallery.box.right + radius)
        return {g.right, p.y};
    return {p.x, p.y < (g.top + g.bottom) / 2 ? g.bottom : g.top};
}

// Cross between gallery openings behind the rail. A Host still in its ramp
// mouth steps back first, or the straight line jams it on the rail end.
inline Vec behindRail(Vec p, Vec goal, const Arena &map) {
    if (opening(map, p.x) == opening(map, goal.x))
        return goal;
    float clear = map.gallery.box.bottom + radius;
    if (p.y < clear)
        return {p.x, clear + .08f};
    return {goal.x, std::max(goal.y, clear + .08f)};
}

template <const Arena &map = foundryMap>
inline Vec waypoint(Vec p, int floor, Vec goal, int destination, bool crown, int via = -1) {
    static const Routes small(map, false), large(map, true);
    auto &routes = crown ? large : small;
    if (crown && destination == ground)
        goal = crownGoal(goal, map);
    if (floor == destination) {
        if (floor == ground)
            return routes.path(p, goal).next;
        return floor == gallery ? behindRail(p, goal, map) : goal;
    }
    if (floor != ground && floor != gallery) {
        Rect r = map.ramps[floor];
        return destination == ground ? r.south() - Vec{0, .2f} : r.north() + Vec{0, .2f};
    }
    // Price both approaches, including the distance across the gallery.
    bool up = floor == ground;
    Route best{{}, 1000};
    for (int i = 0; i < 2; ++i) {
        if (destination != ground && destination != gallery && destination != i)
            continue;
        if (up && destination == gallery && via >= 0 && via != i)
            continue;
        auto r = map.ramps[i];
        Vec bottom = r.south() - Vec{0, .12f}, top = r.north() + Vec{0, radius + .08f};
        Route lower = up || destination == ground ? routes.path(up ? p : goal, bottom)
                                                  : Route{bottom, 0};
        float cost = lower.distance + top.y - bottom.y + ((up ? goal : p) - top).length();
        if (cost < best.distance) {
            Vec next = up ? lower.next : top;
            if (up && (p - r.south()).length() < .24f)
                next = top;
            if (!up && mouth(r, p.x) && p.y <= top.y + .1f)
                next = bottom;
            best = {next, cost};
        }
    }
    return floor == gallery ? behindRail(p, best.next, map) : best.next;
}
} // namespace ashgate::maps
