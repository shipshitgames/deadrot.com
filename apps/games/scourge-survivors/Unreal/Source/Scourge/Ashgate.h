#pragma once
#include "Breach.h"
#include <vector>
namespace ashgate {
struct Point {
    float x, y, z;
    Point operator+(Point v) const { return {x + v.x, y + v.y, z + v.z}; }
    Point operator-(Point v) const { return {x - v.x, y - v.y, z - v.z}; }
    Point operator*(float s) const { return {x * s, y * s, z * s}; }
    Point cross(Point b) const { return {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x}; }
    float dot(Point p) const { return x * p.x + y * p.y + z * p.z; }
    Point unit() const { return *this * (1.f / std::sqrt(std::max(.000001f, dot(*this)))); }
};
// Shared by Foundry.ush (vertex alpha) and the Metal preview.
enum class Finish : unsigned { Glove = 0, Matte = 48, Shadow = 64, Tread = 128, Signal = 192, World = 255 };
struct Vertex {
    Point p, color;
    Finish finish = Finish::World;
};
using Mesh = std::vector<Vertex>;
// Include the approach and landing so a foot can straddle either seam.
inline const maps::Rect *footRamp(const Enemy &e) {
    for (const auto &r : maps::foundryMap.ramps)
        if (e.position.x >= r.left && e.position.x <= r.right &&
            ((e.feet > 0 && e.position.y < r.top + 1) ||
             (e.feet == 0 && e.position.y <= r.bottom && e.position.y > r.bottom - 1)))
            return &r;
    return nullptr;
}
void foundry(Mesh &mesh);
struct CannonPose {
    Point origin, axis, top;
    float scale, left, right;
};
// Unreal consumes the pose directly. The standalone Metal preview draws a proxy.
void actors(Mesh &mesh, const Run &run, bool sculpted = false, CannonPose *weapon = nullptr);
inline float eye(const Run &r) {
    return r.feet + 1.53f + (r.options.reducedMotion ? 0.f : .022f * std::sin(r.stride));
}
} // namespace ashgate
