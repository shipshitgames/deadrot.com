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
struct Vertex {
    Point p, color;
};
using Mesh = std::vector<Vertex>;
void foundry(Mesh &mesh);
void actors(Mesh &mesh, const Run &run, bool sculpted = false);
inline float eye(const Run &r) {
    return 1.53f + (r.options.reducedMotion ? 0.f : .022f * std::sin(r.stride));
}
} // namespace ashgate
