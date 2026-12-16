#include "Ashgate.h"
namespace ashgate {
namespace {
constexpr auto &arena = maps::foundryMap;
constexpr float tau = 6.2831853f;
using Color = unsigned;
constexpr Color ink = 0x100f16, steel = 0x48424a, bone = 0xe6c6a0, acid = 0xbaff24, flare = 0xff7224,
                light = 0xffdda1;
Point rgb(Color c) {
    return {float((c >> 16) & 255) / 255, float((c >> 8) & 255) / 255, float(c & 255) / 255};
}
struct Brush {
    Mesh &m;
    Point origin{};
    Vec forward{0, 1};
    float scale = 1;
    Finish finish = Finish::World;
    Point world(Point p) const {
        return origin +
               Point{p.x * forward.y + p.y * forward.x, p.y * forward.y - p.x * forward.x, p.z} * scale;
    }
    void tri(Point a, Point b, Point c, Point color) {
        m.insert(m.end(), {{world(a), color, finish}, {world(b), color, finish}, {world(c), color, finish}});
    }
    void face(Point a, Point b, Point c, Point d, Color col, float strength = 1) {
        Point color = rgb(col) * strength;
        tri(a, b, c, color);
        tri(c, d, a, color);
    }
    void box(Point center, Point size, Color color) {
        Point h = size * .5f;
        Point a = center - h, b = a + Point{size.x, 0, 0}, c = b + Point{0, size.y, 0},
              d = a + Point{0, size.y, 0}, u{0, 0, size.z};
        face(a, b, b + u, a + u, color, .85f);
        face(b, c, c + u, b + u, color, .52f);
        face(c, d, d + u, c + u, color, .7f);
        face(d, a, a + u, d + u, color, .65f);
        face(a + u, b + u, c + u, d + u, color, 1.15f);
        face(d, c, b, a, color, .35f);
    }
    // Faceted tapered geometry for pipes, chitin plates, limbs and cables.
    void rod(Point a, Point b, float radius, float tip, Color col, int sides = 7) {
        Point dir = (b - a).unit();
        Point u = dir.cross(std::abs(dir.z) > .94f ? Point{1, 0, 0} : Point{0, 0, 1}).unit();
        Point v = dir.cross(u), prev = u;
        for (int i = 1; i <= sides; i++) {
            float angle = tau * i / sides;
            Point next = u * std::cos(angle) + v * std::sin(angle);
            float shade = (prev + next).dot({-.32f, -.21f, .31f});
            face(a + prev * radius, a + next * radius, b + next * tip, b + prev * tip, col,
                 shade > .35f    ? 1.13f
                 : shade > -.18f ? .78f
                                 : .44f);
            if (tip > 0)
                tri(b, b + prev * tip, b + next * tip, rgb(col));
            tri(a, a + next * radius, a + prev * radius, rgb(col) * .65f);
            prev = next;
        }
    }
    void ring(Point p, float radius, float width, Color color, int count = 48) {
        for (int i = 0; i < count; i++) {
            Vec a = heading(tau * i / count), b = heading(tau * (i + 1) / count);
            Point x{a.x, a.y, 0}, y{b.x, b.y, 0};
            face(p + x * radius, p + y * radius, p + y * (radius + width), p + x * (radius + width), color);
        }
    }
};
void railing(Brush &g, float left, float right, float depth, float height) {
    for (float z : {height + .4f, height + .82f})
        g.box({(left + right) * .5f, depth, z}, {right - left, .048f, .048f}, ink);
    for (float x = left; x <= right; x += 1.25f)
        g.box({x, depth, height + .43f}, {.058f, .058f, .86f}, steel);
}

void furnace(Brush &g, float x, float y, float h, float w) {
    // Open ribs on the upper boiler expose the kiln from every approach.
    g.rod({x, y, -10}, {x, y, h}, w, w * .8f, 0x382a2a, 12);
    g.rod({x, y, h * .41f}, {x, y, h * .7f}, w * .98f, w * .94f, 0xff6821, 12);
    for (int k = 0; k < 12; ++k) {
        Vec dir = heading(k * tau / 12);
        float a = x + dir.x * w, b = y + dir.y * w;
        g.rod({a, b, h * .39f}, {a, b, h * .78f}, w * .102f, w * .084f, ink, 5);
    }
    for (float level : {.4f, .55f, .71f, .88f, .99f})
        g.rod({x, y, h * level - .16f}, {x, y, h * level + .14f}, w * 1.14f, w * 1.14f, ink, 12);
    g.rod({x, y, h}, {x, y, h + 2.7f}, w * .62f, w * .51f, steel);
    g.rod({x, y, h + 2.7f}, {x, y, h + 2.85f}, w * .65f, w * .65f, ink);
}

void standard(Brush &g) {
    for (int i = -12; i < 12; ++i) {
        float x = i * .072f;
        float tear = .18f * ((i * i + 17 * i + 180) % 5) + .22f * std::cos(i * 3.1f);
        float y = 11.11f + .047f * std::sin(i * 1.69f);
        g.face({x, y, 7.72f}, {x + .074f, y, 7.72f}, {x + .074f, y - .17f, 5.48f + tear},
               {x, y - .13f, 5.26f + tear}, i % 3 ? 0x9c2118 : 0x781813);
    }
    for (float s : {-1.f, 1.f}) {
        g.face({s * .12f, 10.94f, 7.55f}, {s * .56f, 10.94f, 6.94f}, {s * .1f, 10.88f, 6.03f},
               {s * .18f, 10.91f, 6.92f}, 0xe4b185);
        g.tri({s * .18f, 10.91f, 6.92f}, {s * .1f, 10.88f, 6.03f}, {s * .04f, 10.92f, 6.64f}, rgb(bone));
    }
}

Brush portal(Mesh &mesh, const maps::Gate &entry) {
    // The spawn slots sit just inside the lintel, clear of the wall.
    Vec outward = entry.inward * -1;
    Vec jamb = entry.center + outward * (arena.floorHalfSize - .94f - entry.center.dot(outward));
    return {mesh, {jamb.x, jamb.y, 0}, outward};
}
void sideGate(Brush g) {
    // A dark throat behind the signal stays legible in furnace haze.
    g.finish = Finish::Matte;
    g.box({0, .13f, 1.8f}, {4.65f, .22f, 3.6f}, ink);
    // Iron shutters with a hot seam at the bottom of the shaft.
    for (int j = -4; j <= 4; ++j) {
        float x = j * .44f;
        g.box({x, 0, 1.53f}, {.41f, .022f, 2.95f}, j % 2 ? 0x39282c : 0x30222b);
        for (float z : {.2f, .51f})
            g.box({x, -.02f, z}, {.29f, .012f, .105f}, z < .3f ? 0xed6422 : 0x963c1a);
    }
    g.finish = Finish::World;
    g.box({0, 0, 3.56f}, {5.14f, .42f, .46f}, steel);
    for (float s : {-1.f, 1.f}) {
        g.box({s * 2.26f, 0, 1.66f}, {.44f, .42f, 3.32f}, 0x674234);
        for (float z : {.32f, 1.62f, 3.16f})
            g.box({s * 2.26f, -.06f, z}, {.55f, .37f, .15f}, steel);
        g.box({s * 2, -.09f, 1.58f}, {.09f, .15f, 3.16f}, flare);
        g.rod({s * 2, -.08f, 2.58f}, {s * 1.25f, -.08f, 3.35f}, .16f, .16f, steel, 4);
    }
    for (int j = -4; j <= 4; ++j)
        g.box({j * .39f, -.05f, 3.12f}, {.28f, .14f, .5f}, 0x443335);
}
void signal(Brush g, const Run &r) {
    // Only the two light strips and chevrons change during the warning.
    g.finish = Finish::Signal;
    float glow = r.options.reducedMotion ? 1.f : .88f + .12f * std::cos(r.warning.remaining * 10);
    for (float s : {-1.f, 1.f}) {
        float x = s * 2.26f;
        g.face({x - .13f, -.26f, .45f}, {x + .13f, -.26f, .45f}, {x + .13f, -.26f, 3.05f},
               {x - .13f, -.26f, 3.05f}, flare, glow);
        for (float z : {3.55f, 4.12f})
            g.face({0, -.27f, z}, {s * 1.14f, -.27f, z + .48f}, {s * 1.14f, -.27f, z + .78f},
                   {0, -.27f, z + .3f}, light, glow);
    }
}

void block(Brush &g, maps::Block b, Color color) {
    const auto &r = b.box;
    g.box({r.south().x, (r.bottom + r.top) * .5f, b.base + b.height * .5f},
          {r.right - r.left, r.top - r.bottom, b.height}, color);
}
void stack(Brush &g, maps::Block b) {
    // Solid furnace casing with a recessed grille painted onto each face.
    block(g, b, 0x513839);
    auto r = b.box;
    for (Vec n : {Vec{0, 1}, Vec{1, 0}, Vec{0, -1}, Vec{-1, 0}}) {
        float w = (n.x ? r.top - r.bottom : r.right - r.left) * .5f;
        Vec center{r.south().x, (r.bottom + r.top) * .5f};
        Vec p = center - n * ((n.x ? r.right - r.left : r.top - r.bottom) * .5f);
        Brush wall{g.m, {p.x, p.y, b.base}, n};
        auto panel = [&](float x, float z, float width, float height, float offset, Color c) {
            wall.face({x, -offset, z}, {x + width, -offset, z}, {x + width, -offset, z + height},
                      {x, -offset, z + height}, c);
        };
        for (float z : {.06f, b.height - .32f})
            panel(-w, z, 2 * w, .25f, .005f, ink);
        for (float x : {-w, w - .12f})
            panel(x, .32f, .12f, b.height - .64f, .005f, steel);
        panel(-w * .7f, b.height * .36f, 1.4f * w, .78f, .006f, ink);
        for (int j = -2; j <= 2; ++j)
            panel((j * .24f - .06f) * w, b.height * .36f + .1f, w * .12f, .58f, .012f, 0xff6321);
    }
}

// Paint chevrons in the plane of the walking surface, pointing along the exit.
void arrows(Brush g, Vec p, float z, float grade, float direction) {
    g.finish = Finish::Signal;
    for (float offset : {0.f, .44f})
        for (float s : {-1.f, 1.f}) {
            auto mark = [&](float x, float y) {
                float dy = direction * (offset + y);
                return Point{p.x + s * x, p.y + dy, z + grade * dy + .008f};
            };
            g.face(mark(0, .29f), mark(.58f, 0), mark(.58f, .15f), mark(0, .44f), light);
        }
}
void ramp(Brush g, maps::Rect r) {
    auto point = [r](float x, float y) { return Point{x, y, arena.slope(r, y)}; };
    for (float x : {r.left, r.right})
        g.tri(point(x, r.bottom), {x, r.top, 0}, point(x, r.top), rgb(0x47343a));
    g.finish = Finish::Tread;
    g.face(point(r.left, r.bottom), point(r.right, r.bottom), point(r.right, r.top),
           point(r.left, r.top), 0x454451);
    g.finish = Finish::Signal;
    for (float x : {r.left, r.right - .11f}) {
        Point a = point(x, r.bottom) + Point{0, 0, .005f}, b = point(x, r.top) + Point{0, 0, .005f};
        Point strip{.11f, 0, 0};
        g.face(a, a + strip, b + strip, b, flare);
    }
    arrows(g, r.south(), 0, arena.deck() / (r.top - r.bottom), 1);
}
void gallery(Brush g) {
    for (auto cover : arena.cover)
        stack(g, cover);
    for (int i = 0; i < 2; ++i) {
        block(g, arena.pier(i), 0x413139);
        ramp(g, arena.ramps[i]);
    }
    auto r = arena.gallery.box;
    float z = arena.deck();
    block(g, arena.gallery, ink);
    g.finish = Finish::Tread;
    g.face({r.left, r.bottom, z + .003f}, {r.right, r.bottom, z + .003f},
           {r.right, r.top, z + .003f}, {r.left, r.top, z + .003f}, 0x454451);
    g.finish = Finish::World;
    for (auto rail : arena.rails()) {
        auto cap = rail;
        cap.height = .085f;
        rail.height -= cap.height;
        cap.base += rail.height;
        block(g, rail, steel);
        block(g, cap, 0xd78042);
    }
    float y = r.bottom;
    g.finish = Finish::Signal;
    g.face({arena.gapLeft, y - .005f, arena.gallery.base}, {arena.gapRight, y - .005f, arena.gallery.base},
           {arena.gapRight, y - .005f, z}, {arena.gapLeft, y - .005f, z}, flare);
    arrows(g, {(arena.gapLeft + arena.gapRight) * .5f, y + 1.03f}, z, 0, -1);
    for (float x : {arena.gapLeft, arena.gapRight - .14f})
        g.face({x, y, z + .007f}, {x + .14f, y, z + .007f}, {x + .14f, y + .93f, z + .007f},
               {x, y + .93f, z + .007f}, flare);
}

void gate(Brush &g, int index) {
    // Keep the side yards open above the parapet so the furnaces have depth.
    bool doors = index == maps::North || index == maps::South;
    g.box({0, 12.58f, 1.05f}, {2 * arena.floorHalfSize, .86f, 2.1f}, 0x30292b);
    railing(g, -12, 12, 12, 2.1f);
    furnace(g, -12, 21, 13.4f + index, 2.2f);
    furnace(g, 6, 25, 17 - index, 2.7f);
    furnace(g, 14, 18, 9.3f + index, 1.3f);
    for (int k = 0; k < 9; k++) {
        float x = -19 + k * 4.6f, h = 8 + ((k * 13 + index * 3) % 11);
        g.rod({x, 29, -10}, {x, 29, h}, .83f, .49f, 0x26202a);
        g.rod({x, 29, h - .65f}, {x, 29, h - .4f}, .6f, .6f, flare);
    }
    float deck = 5.1f + index * .93f;
    g.box({0, 16, deck}, {35, 1.4f, .26f}, ink);
    railing(g, -17, 17, 15.3f, deck);
    for (int i = -4; i <= 4; ++i) {
        float x = i * 3.7f;
        g.box({x, 15.34f, deck * .5f}, {.27f, .35f, deck}, steel);
        g.rod({x, 15.34f, deck - 2.1f}, {x + 1.79f, 15.34f, deck}, .12f, .12f, ink, 4);
        g.rod({x, 15.34f, deck - 2.1f}, {x - 1.79f, 15.34f, deck}, .12f, .12f, ink, 4);
        g.box({x, 11.98f, 1.12f}, {.42f, .38f, 2.24f}, steel);
        g.box({x, 11.75f, .88f}, {.075f, .045f, .8f}, flare);
    }
    for (int i = 0; i < 3; i++) {
        Point last{-12, 12, 8.35f};
        for (int j = 1; j <= 24; j++) {
            float t = j / 24.f;
            Point next{-12 + t * 24, 12 + .3f * i,
                       8.35f + t * (1 + i) - (1.2f + .62f * i) * std::sin(3.14159f * t)};
            g.rod(last, next, .034f, .034f, ink, 4);
            last = next;
        }
    }
    if (!doors) {
        sideGate(portal(g.m, arena.gates[index]));
        for (int k = 0; k < 3; k++) {
            float z = 3.1f + k * .85f, w = k == 2 ? .54f : .23f;
            float x = -5 + k * 3.f;
            g.rod({-13, 12.5f, z}, {x, 12.5f, z}, w, w, 0x6a3627, 12);
            g.rod({x, 12.5f, z}, {x + .74f, 12.5f, z + .74f}, w, w, 0x663425, 12);
            g.rod({x + .74f, 12.5f, z + .74f}, {x + .74f, 12.5f, 12}, w, w, 0x552f26, 12);
            for (float b = -12; b < x; b += 2.05f)
                g.rod({b, 12.5f, z}, {b + .14f, 12.5f, z}, w * 1.22f, w * 1.22f, steel, 12);
        }
        return;
    }
    g.box({0, 12.66f, 4.04f}, {8.5f, 1.35f, 8.08f}, ink);
    g.box({0, 11.78f, 7.6f}, {9.2f, .7f, .44f}, 0x503b36);
    railing(g, -4.5f, 4.5f, 11.46f, 7.85f);
    for (float s : {-1.f, 1.f}) {
        for (int j = 0; j < 7; j++) {
            float x = s * (.25f + .42f * j);
            g.box({x, 11.9f, 3.55f}, {.404f, .29f, 7.1f}, j % 3 ? 0x3e3030 : 0x513a32);
        }
        for (float z : {.35f, 3.45f, 6.87f}) {
            g.box({s * 1.55f, 11.65f, z}, {2.96f, .23f, .27f}, steel);
            for (int j = 0; j < 9; j++)
                g.box({s * (.22f + .32f * j), 11.51f, z}, {.071f, .072f, .071f}, 0x8c6b51);
        }
        for (float z : {.53f, 6.71f})
            g.rod({s * 2.83f, 11.62f, z}, {s * .21f, 11.62f, 3.45f}, .19f, .19f, 0x564039, 4);
        g.box({s * .16f, 11.54f, 3.5f}, {.19f, .22f, 7}, 0x6a4432);
        g.box({s * 3.63f, 11.98f, 4.02f}, {1.37f, 1.45f, 8.04f}, 0x66544c);
        for (float x : {3.06f, 4.22f})
            g.box({s * x, 11.19f, 4.04f}, {.17f, .25f, 8.08f}, ink);
        for (float z : {.36f, 3.4f, 6.21f, 7.99f})
            g.box({s * 3.63f, 11.22f, z}, {1.69f, .5f, .19f}, 0x43332e);
        g.box({s * 3.36f, 11.14f, 1.7f}, {.083f, .06f, 2.8f}, flare);
        g.box({s * 3.63f, 11.16f, 7.09f}, {1.08f, .21f, 1.52f}, 0xff842a);
        for (int j = 0; j < 4; j++) {
            g.box({s * (3.13f + .33f * j), 10.99f, 7.09f}, {.074f, .17f, 1.62f}, ink);
            g.box({s * 3.63f, 11, 6.31f + j * .52f}, {1.24f, .16f, .085f}, ink);
        }
    }
    g.box({0, 11.79f, 3.48f}, {.047f, .21f, 6.96f}, light);
    standard(g);
}
} // namespace
void foundry(Mesh &mesh) {
    mesh.clear();
    Brush g{mesh};
    g.box({0, 0, -.17f}, {2 * arena.floorHalfSize, 2 * arena.floorHalfSize, .22f}, ink);
    for (int i = -6; i < 6; i++)
        for (int j = -6; j < 6; j++) {
            float x = i * 2 + 1.f, y = j * 2 + 1.f;
            g.box({x, y, -.06f}, {1.977f, 1.979f, .12f}, (i * 7 + j) % 3 ? 0x322d32 : 0x393336);
        }
    for (int i = 0; i < 4; i++) {
        g.forward = arena.gates[i].inward * -1;
        gate(g, i);
    }
    gallery(Brush{mesh});
}
namespace {
// Clip one shaded disc to each supporting plane. The pieces meet at the
// changes of grade without bridging the gap or projecting past the sides.
void shadow(Mesh &mesh, const Enemy &e, float scale) {
    auto ramp = footRamp(e);
    auto deck = arena.gallery.box;
    float radius = scale * .86f;
    auto slice = [&](float low, float high, float left, float right, float level, bool inclined) {
        float a = std::max(low, e.position.y - radius), b = std::min(high, e.position.y + radius);
        if (a >= b)
            return;
        // Fade to the floor beneath: dry steel reads lighter than the wet plates.
        Point fall = rgb(inclined || level > 0 ? 0x43444f : 0x312c31);
        auto vertex = [&](float x, float y) {
            Vec d = Vec{x, y} - e.position;
            float fade = std::min(1.f, d.dot(d) / (radius * radius));
            float z = inclined ? arena.slope(*ramp, y) : level;
            // Give darker pixels depth priority wherever two shadows overlap.
            float bias = .019f - .008f * fade;
            return Vertex{{x, y, z + bias}, rgb(0x0b0910) + fall * fade, Finish::Shadow};
        };
        Vertex center = vertex(e.position.x, std::clamp(e.position.y, a, b));
        Vertex lastL{}, lastR{};
        // A triangle fan costs 24 vertices on a single plane. Add a chord at a cut.
        for (float t : {0.f, .146447f, .5f, .853553f, 1.f}) {
            float y = a + (b - a) * t;
            float dy = y - e.position.y;
            float w = std::sqrt(std::max(0.f, radius * radius - dy * dy));
            Vertex l = vertex(std::max(left, e.position.x - w), y);
            Vertex r = vertex(std::min(right, e.position.x + w), y);
            if (t > 0)
                mesh.insert(mesh.end(), {center, lastL, l, center, r, lastR});
            if (((t == 0 && a == low) || (t == 1 && b == high)) && y != center.p.y) {
                Vertex mid = vertex(e.position.x, y);
                mesh.insert(mesh.end(), {center, l, mid, center, mid, r});
            }
            lastL = l;
            lastR = r;
        }
    };
    float edge = arena.floorHalfSize;
    if (e.feet == 0 || ramp)
        slice(-edge, ramp ? ramp->bottom : edge, -edge, edge, 0, false);
    if (ramp)
        slice(ramp->bottom, ramp->top, ramp->left, ramp->right, 0, true);
    if (e.feet > 0)
        slice(deck.bottom, deck.top, deck.left, deck.right, arena.deck(), false);
}
void host(Brush g, const Enemy &e, const Run &run, bool sculpted) {
    g.origin = {e.position.x, e.position.y, e.feet};
    g.forward = (run.player - e.position).unit();
    bool hound = e.type == Host::Hound;
    g.scale = e.type == Host::Crown ? 1.85f : hound ? .63f : 1;
    float walk = std::sin(e.gait), lift = .058f * std::abs(walk), lunging = std::max(0.f, e.attack - .85f);
    Color shell = e.hit > 0 ? 0xffdc87 : 0x593942, hide = e.hit > 0 ? flare : 0x30222b;
    shadow(g.m, e, g.scale);
    if (e.rush && !e.hit)
        shell = flare;
    if (sculpted)
        return;
    float height = (hound ? .68f : 1.04f) + lift;
    Point pelvis{0, 0, height}, chest{0, .24f + lunging, height + .48f};
    g.rod(pelvis, chest, .22f, .47f, hide);
    g.rod(chest, chest + Point{0, .08f, .22f}, .47f, .25f, shell);
    for (float side : {-1.f, 1.f}) {
        float stride = side * walk;
        Point hip = pelvis + Point{side * .2f, 0, 0};
        Point knee{side * .34f, .19f + .24f * stride, height * .48f};
        Point foot{side * .35f, .48f * stride - .23f, .12f + .2f * std::max(0.f, stride)};
        if (auto *ramp = footRamp(e)) {
            float ground = std::clamp(arena.slope(*ramp, g.world(foot).y), 0.f, arena.deck());
            foot.z += (ground - e.feet) / g.scale;
        }
        g.rod(hip, knee, .2f, .15f, shell);
        g.rod(knee, foot, .16f, .083f, hide);
        g.rod(knee + Point{0, .11f, .1f}, knee + Point{0, .16f, -.21f}, .115f, .028f, bone);
        g.rod(foot, foot + Point{0, .33f, -.1f}, .134f, .02f, ink);
        Point shoulder = chest + Point{side * .45f, 0, .07f};
        Point elbow = shoulder + Point{side * .29f, -.12f - .22f * stride, -.48f};
        Point claw = elbow + Point{side * .13f, .61f - .35f * stride, -.38f + lunging};
        g.rod(shoulder, elbow, .22f, .115f, hide);
        g.rod(elbow, claw, .17f, .11f, shell);
        g.rod(shoulder + Point{0, -.17f, -.09f}, shoulder + Point{0, .12f, .1f}, .29f, .22f, shell);
        for (int k = 0; k < 3; k++) {
            Point p = shoulder + Point{side * .09f * k, 0, .14f};
            g.rod(p, p + Point{side * (.14f + .1f * k), -.22f, .47f - .1f * k}, .106f, 0, k ? hide : bone, 5);
            g.rod(claw + Point{side * .067f * k, 0, 0}, claw + Point{side * (k * .085f - .12f), .34f, -.31f},
                  .056f, 0, bone, 5);
            Point rib = chest + Point{side * (.39f - .055f * k), .14f, -.155f * k};
            Point curve = rib + Point{-side * .113f, .199f, -.102f};
            g.rod(rib, curve, .063f, .049f, 0xae795c, 5);
            g.rod(curve, curve + Point{-side * .16f, .11f, .033f}, .05f, .009f, bone, 5);
        }
        // Exposed parasite tendril coiling out of the stolen shoulder plate.
        Point p = shoulder;
        for (int k = 1; k <= 8; k++) {
            float t = float(k) / 8;
            Point next = shoulder + Point{side * (t * .97f + .14f * std::sin(t * 6)),
                                          .14f * std::sin(5 * t + run.time * 3),
                                          std::sin(t * 3) * .65f + .28f * t * std::cos(run.time * 4 + side)};
            g.rod(p, next, .084f * (1 - t) + .014f, .073f * (1 - t), k == 7 ? acid : ink, 5);
            p = next;
        }
    }
    Point skull = chest + Point{0, .39f, .17f + .04f * walk};
    g.rod(skull + Point{0, -.32f, .11f}, skull, .26f, .21f, ink);
    for (float side : {-1.f, 1.f}) {
        // The paired split mask opens towards the parasite's glow.
        Point crest = skull + Point{side * .19f, -.18f, .39f};
        Point brow = skull + Point{side * .025f, .252f, .11f};
        Point cheek = skull + Point{side * .216f, .1f, .04f};
        Point jaw = skull + Point{side * .033f, .274f, -.254f};
        Point ridge = skull + Point{side * .133f, .26f, .127f};
        g.tri(brow, crest, ridge, rgb(0xffdfb3));
        g.tri(crest, cheek, ridge, rgb(0xb78a73));
        g.tri(cheek, ridge, jaw, rgb(0x926452));
        g.tri(ridge, brow, jaw, rgb(bone));
        g.rod(brow, jaw, .01f, .004f, acid, 4);
        g.rod(cheek, cheek + Point{side * .028f, .16f, -.22f}, .077f, 0, bone);
        for (int k = 0; k < 3; k++) {
            Point edge = chest + Point{side * (.35f + .05f * k), .245f, .07f - .09f * k};
            Point outer = edge + Point{side * .33f, -.08f, -.095f};
            Point peak = edge + Point{side * .087f, -.16f, .246f};
            g.tri(edge, outer, peak, rgb(k ? 0xab7961 : bone));
            g.rod(peak, outer, .024f, 0, k ? hide : light, 4);
        }
    }
    Point core = chest + Point{0, .37f, -.16f};
    g.rod(core, core + Point{0, .11f, 0}, .17f, .114f, ink);
    g.rod(core + Point{0, .11f, 0}, core + Point{0, .18f, 0}, .114f, .059f, acid);
}
float ease(float t) {
    t = std::clamp(t, 0.f, 1.f);
    return t * t * (3 - 2 * t);
}

// Build in eye space with the wrist as the pivot. Each joint follows its
// parent, so a casting motion never pulls a fingertip off the glove.
void gauntlet(Brush g, const Run &r) {
    const auto first = g.m.size();
    constexpr Color hide = 0x291e1e, plate = 0x41404a, brass = 0xb46a32;
    constexpr Color gems[] = {0xff651b, 0x68bbff, 0xffbd66};
    const Color power = gems[r.lastAugment];
    float age = r.time - r.attuned;
    float lift = ease(age / .36f) * (1 - ease((age - .79f) / .44f));
    float clench = ease(age / .27f) * (1 - ease((age - .36f) / .19f));
    float reveal = ease((age - .38f) / .19f) * (1 - ease((age - .67f) / .48f));
    float nova = r.pulse / .45f;
    float beat = (r.time - r.lastCast) / std::min(.29f, r.interval);
    float cast = ease(beat / .19f) * (1 - ease((beat - .19f) / .81f));
    float motion = r.options.reducedMotion ? .22f : 1.f;
    float sway = std::sin(r.stride) * .009f;
    float breath = std::sin(r.time * 2.6f) * .006f;
    float kick = (cast * .046f + nova * .114f) * motion;
    Point wrist = {.346f + motion * (sway - .125f * lift), .485f + kick + .053f * lift * motion,
                   -.301f + motion * (breath + .008f * std::cos(r.stride * 2) + .133f * lift) + kick * .35f};
    Point arm{.467f, .24f, -.53f};
    Point fore = wrist - arm;
    Point up = Point{-.09f - .24f * lift * motion, .81f + kick * 5, .87f + .33f * lift * motion}.unit();
    Point right = Point{1, .05f, -.38f}.unit();
    Point back = right.cross(up).unit();
    right = up.cross(back);
    float roll = motion * (.65f * lift - .29f * reveal - .17f * cast + .04f * std::sin(r.time * 2));
    right = right * std::cos(roll) + back * std::sin(roll);
    back = right.cross(up);
    auto local = [&](float x, float y, float z) { return wrist + right * x + up * y + back * z; };
    // Elliptical sections connect the sleeve, wrist and tapered leather palm.
    auto band = [&](Point a, Point b, float ax, float az, float bx, float bz, Color c) {
        auto radial = [&](Vec h, float x, float z) { return right * (x * h.x) + back * (z * h.y); };
        Vec prev = heading(0);
        for (int i = 1; i <= 12; i++) {
            Vec next = heading(tau * i / 12);
            g.face(a + radial(prev, ax, az), a + radial(next, ax, az), b + radial(next, bx, bz),
                   b + radial(prev, bx, bz), c, .79f + .19f * next.y);
            prev = next;
        }
    };
    band(arm, wrist, .117f, .105f, .061f, .05f, hide);
    for (int i = 0; i < 4; i++) {
        float t = .31f + i * .17f;
        float w = .126f - t * .056f;
        Point p = arm + fore * t;
        band(p, p + fore * .14f, w, w * .88f, w - .011f, w * .88f - .008f, plate);
        band(p, p + fore * .018f, w + .002f, w * .88f + .002f, w, w * .88f, brass);
    }
    band(wrist - fore * .118f, wrist, .084f, .068f, .069f, .057f, brass);
    band(wrist - fore * .102f, wrist - fore * .038f, .084f, .068f, .076f, .062f, ink);
    band(wrist - fore * .081f, wrist - fore * .064f, .082f, .067f, .08f, .066f, power);
    Point knuckles = local(0, .122f, 0);
    band(wrist, local(0, .068f, 0), .064f, .049f, .089f, .042f, hide);
    band(local(0, .068f, 0), knuckles, .089f, .042f, .086f, .032f, hide);
    // Overlapping finger shells, with separate leather hinge and fingertip.
    auto finger = [&](Point a, Point b, float w, bool distal) {
        Point d = b - a;
        g.rod(a - d * .14f, b + d * .055f, w, w * .84f, hide, 7);
        g.rod(a + d * .1f, b - d * .2f, w * 1.07f, w * .96f, plate, 8);
        g.rod(a + d * .10f, a + d * .17f, w * 1.1f, w * 1.08f, brass, 8);
        if (distal)
            g.rod(b - d * .28f, b + d * .18f, w * .99f, w * .47f, steel, 8);
    };
    float open = std::max({reveal, nova, .65f * cast});
    for (int i = 0; i < 4; i++) {
        float u = i - 1.5f;
        float length = i == 3 ? .76f : i == 1 ? 1.06f : .95f;
        Point joint = local(.041f * u, .125f - .009f * u * u, .005f);
        Point base = local(.028f * u, .033f, .021f);
        g.rod(base, joint, .026f, .023f, plate, 8);
        g.rod(base + back * .024f, joint + back * .021f, .002f, .001f, brass, 4);
        float curl = .43f + .089f * i + .05f * std::sin(r.time * 3 + i) + .74f * clench - .48f * open;
        const float lengths[] = {.068f, .046f, .035f};
        for (int j = 0; j < 3; j++) {
            float angle = curl * (.69f + j * .97f);
            Point tangent =
                up * std::cos(angle) - back * std::sin(angle) + right * (u * (.154f + open * .139f));
            Point tip = joint + tangent.unit() * (lengths[j] * length);
            finger(joint, tip, (.021f - j * .0025f) * (i == 3 ? .87f : 1.f), j == 2);
            joint = tip;
        }
    }
    Point thumb = local(-.074f, .045f, -.012f);
    Point mid = local(-.128f + .051f * clench, .061f, -.038f - .037f * clench);
    Point nail =
        mid + up * .047f - back * (.044f + clench * .019f) + right * (.008f + .04f * clench - .03f * open);
    g.rod(wrist, thumb, .046f, .034f, hide, 9);
    finger(thumb, mid, .029f, false);
    finger(mid, nail, .024f, true);

    // Every choice in the draft sockets a coloured stud. The inlaid crest
    // opens in three stages and stays on the hand for the rest of the run.
    Point socket = local(0, .067f, .049f);
    float grow = ease((age - .28f) / .34f);
    g.rod(socket - back * .017f, socket, .055f, .046f, brass, 8);
    g.rod(socket, socket + back * .004f, .041f, .039f, ink, 8);
    for (int i = 0; i < 3; i++) {
        int count = r.augments[i];
        if (!count)
            continue;
        float t = i == r.lastAugment ? grow : 1;
        float x = (i - 1) * .041f;
        Point root = local(x, .008f, .061f);
        g.rod(root, root + back * (.004f + .009f * t), .013f, .009f, gems[i], 6);
        for (int j = 0; j < std::min(3, count); j++) {
            Point p = local(x, .101f + j * .01f, .041f);
            g.rod(p - right * .013f, p + right * .013f, .003f, .003f, gems[i], 4);
        }
    }
    int tiers = std::min(3, r.augments[0] + r.augments[1] + r.augments[2]);
    for (int i = 0; i < tiers; ++i) {
        float t = i == tiers - 1 ? grow : 1;
        for (float s : {-1.f, 1.f}) {
            Point a = socket + back * .006f + right * (s * (.005f + i * .011f));
            Point b =
                a + (up * (.031f + .009f * i) + right * (s * .018f) + back * (.012f + reveal * .012f)) * t;
            g.rod(a - up * .018f, b, .008f, .001f, i == 0 ? power : brass, 5);
        }
    }
    float radius = .011f + .0035f * tiers + .006f * cast + .011f * reveal;
    Point core = socket + back * .011f;
    g.rod(core - back * .009f, core + back * .009f, radius, radius * .53f, power, 6);
    // Release a short spiral from the cuff. It dies away without a screen flash.
    if (reveal > 0 && !r.options.reducedMotion) {
        for (int j = 0; j < 3; j++) {
            Point previous{};
            for (int i = 0; i <= 16; i++) {
                float t = i / 16.f;
                Vec d = heading(age * 8 + j * tau / 3 + t * 2.85f);
                Point p = socket + (right * d.x + up * d.y) * (.052f + reveal * (.027f + t * .069f)) +
                          back * (.03f + t * .047f);
                if (i)
                    g.rod(previous, p, .0022f * t, .0025f * t, power, 3);
                if (i % 4 == 0) {
                    Point spark = p + (p - socket) * (.37f * reveal);
                    g.rod(spark, spark + (right * d.y - up * d.x) * (.016f * reveal), .003f * reveal, 0,
                          power, 4);
                }
                previous = p;
            }
        }
    }
    if (cast > .03f || nova > 0) {
        Point from = local(-.064f, .152f, -.103f);
        float size = .016f * std::max(cast, nova);
        for (int i = 0; i < 5; i++) {
            Vec h = heading(tau * i / 5 + beat * 2);
            Point arc = from + Point{-.062f, .22f, .018f} + Point{h.x, 0, h.y} * (size * 2.9f);
            g.rod(from, arc, size * .62f, size * .28f, power, 4);
            g.rod(arc, from + Point{-.16f, .57f, .061f}, size * .28f, 0, power, 4);
        }
    }

    // Follow camera pitch around the eye, including during an upgrade.
    float cs = std::cos(r.pitch), sn = std::sin(r.pitch);
    g.origin = {r.player.x, r.player.y, eye(r)};
    g.forward = r.facing();
    // Uniform eye-space scaling preserves the silhouette inside the player's clearance.
    g.scale = .32f;
    for (auto i = first; i < g.m.size(); ++i) {
        g.m[i].finish = Finish::Glove;
        Point p = g.m[i].p;
        g.m[i].p = g.world({p.x, p.y * cs - p.z * sn, p.z * cs + p.y * sn});
    }
}
} // namespace
void actors(Mesh &mesh, const Run &run, bool sculpted) {
    mesh.clear();
    Brush g{mesh};
    for (auto &e : run.enemies)
        if (e.alive())
            host(g, e, run, sculpted);
    for (int i = 0; i < 180; i++) {
        float t = run.time * .8f + i;
        Point p{std::sin(i * 32.7f) * 11 + .3f * std::sin(t), 11 * std::cos(14.86f * i),
                std::fmod(t * .82f, 7.f)};
        g.tri(p, p + Point{.016f, .012f, 0}, p + Point{.03f, .02f, .075f}, rgb(i % 3 ? flare : light));
    }
    if (run.warning.remaining > 0) {
        signal(portal(mesh, arena.gates[maps::West]), run);
        if (run.warning.pincer)
            signal(portal(mesh, arena.gates[maps::East]), run);
    }
    // Nova is a wave in air. Keep it level as it crosses the open drop.
    if (run.pulse > 0)
        g.ring({run.player.x, run.player.y, run.feet + .24f}, (.45f - run.pulse) * 13, .22f, light);
    if (run.flash > 0) {
        Point hit{run.impact.x, run.impact.y, run.impactHeight};
        for (int i = 0; i < 12; i++) {
            Vec h = heading(i * tau / 12);
            g.rod(hit, hit + Point{h.x * run.flash * 6, h.y * run.flash * 6, .32f * std::sin(i * 2.f)}, .035f,
                  0, light, 3);
        }
    }
    gauntlet(g, run);
}
} // namespace ashgate
