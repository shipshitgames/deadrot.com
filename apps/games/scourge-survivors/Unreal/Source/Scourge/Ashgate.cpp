#include "Ashgate.h"
namespace ashgate {
namespace {
constexpr float tau = 6.2831853f;
using Color = unsigned;
constexpr Color ink = 0x100f16, steel = 0x48424a, ochre = 0xc43513, bone = 0xe6c6a0, acid = 0xbaff24,
                flare = 0xff7224, light = 0xffdda1;
Point rgb(Color c) {
    return {float((c >> 16) & 255) / 255, float((c >> 8) & 255) / 255, float(c & 255) / 255};
}
struct Brush {
    Mesh &m;
    Point origin{};
    Vec forward{0, 1};
    float scale = 1;
    Point world(Point p) const {
        return origin +
               Point{p.x * forward.y + p.y * forward.x, p.y * forward.y - p.x * forward.x, p.z} * scale;
    }
    void tri(Point a, Point b, Point c, Point color) {
        m.insert(m.end(), {{world(a), color}, {world(b), color}, {world(c), color}});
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
    g.rod({x, y, 0}, {x, y, h}, w, w * .8f, 0x382a2a, 12);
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

void gate(Brush &g, int index) {
    // Keep the side yards open above the parapet so the furnaces have depth.
    bool doors = index % 2 == 0;
    g.box({0, 12.58f, 1.05f}, {25, .86f, 2.1f}, 0x30292b);
    railing(g, -12, 12, 12, 2.1f);
    furnace(g, -12, 21, 13.4f + index, 2.2f);
    furnace(g, 6, 25, 17 - index, 2.7f);
    furnace(g, 14, 18, 9.3f + index, 1.3f);
    for (int k = 0; k < 9; k++) {
        float x = -19 + k * 4.6f, h = 8 + ((k * 13 + index * 3) % 11);
        g.rod({x, 29, 0}, {x, 29, h}, .83f, .49f, 0x26202a);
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
    g.box({0, 0, -.17f}, {25, 25, .22f}, ink);
    for (int i = -6; i < 6; i++)
        for (int j = -6; j < 6; j++) {
            float x = i * 2 + 1.f, y = j * 2 + 1.f;
            g.box({x, y, -.06f}, {1.977f, 1.979f, .12f}, (i * 7 + j) % 3 ? 0x322d32 : 0x393336);
        }
    for (int i = 0; i < 4; i++) {
        g.forward = heading(tau * i / 4);
        gate(g, i);
        g.box({0, 5.8f, .004f}, {11.66f, .5f, .006f}, ink);
        for (int k = -48; k < 49; k++)
            g.box({k * .12f, 5.8f, .009f}, {.039f, .47f, .012f}, steel);
        for (float y : {5.54f, 6.06f})
            g.box({0, y, .009f}, {12, .069f, .011f}, 0x8b5136);
    }
}
namespace {
void host(Brush g, const Enemy &e, const Run &run, bool sculpted) {
    g.origin = {e.position.x, e.position.y, 0};
    g.forward = (run.player - e.position).unit();
    bool hound = e.type == Host::Hound;
    g.scale = e.type == Host::Crown ? 1.85f : hound ? .63f : 1;
    float walk = std::sin(e.gait), lift = .058f * std::abs(walk), lunging = std::max(0.f, e.attack - .85f);
    Color shell = e.hit > 0 ? 0xffdc87 : 0x593942, hide = e.hit > 0 ? flare : 0x30222b;
    for (int i = 0; i < 4; i++) {
        float radius = .94f - .127f * i;
        g.rod({0, 0, .023f + .001f * i}, {0, 0, .024f + .001f * i}, radius, radius, 0x30252b - i * 0x090708,
              16);
    }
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
void gauntlet(Brush g, const Run &run) {
    // A first-person Pyre relic, in camera-relative metres.
    g.origin = {run.player.x, run.player.y, eye(run)};
    g.forward = run.facing();
    float flash = run.flash / .09f;
    g.origin.z += .015f * flash + .006f * std::cos(run.stride);
    Point wrist{.346f, .462f, -.292f}, palm{.343f, .552f, -.183f};
    Point tip{.243f, .65f - .035f * flash, -.157f};
    Point arm{.437f, .235f, -.499f};
    float flex = .006f * std::sin(run.time * 4) + .034f * flash;
    constexpr Color leather = 0x251d1d, iron = 0x434047, bronze = 0x985938;
    Point along = wrist - arm;
    g.rod(arm, wrist, .122f, .073f, leather, 16);
    for (int i = 0; i < 6; i++) {
        float t = .1f + i * .155f;
        Point from = arm + along * t;
        float w = .13f - .054f * t;
        g.rod(from, from + along * .12f, w, w - .009f, i == 5 ? bronze : iron, 16);
        g.rod(from, from + along * .018f, w + .001f, w + .001f, bronze, 16);
        g.rod(from + along * .12f, from + along * .133f, w - .009f, w - .008f, flare, 16);
    }
    Point heel = wrist + (palm - wrist) * .36f;
    g.rod(wrist, heel, .069f, .075f, leather, 16);
    g.rod(heel, palm, .075f, .079f, leather, 16);
    for (int j = 0; j < 4; ++j) {
        Point a = wrist + (palm - wrist) * (.08f + .19f * j);
        g.rod(a, a + (palm - wrist) * .13f, .079f, .076f, j ? iron : bronze, 16);
        g.rod(a, a + (palm - wrist) * .022f, .081f, .08f, j ? ochre : bone, 16);
    }
    auto digit = [&](Point a, Point b, float radius) {
        Point step = b - a;
        g.rod(a - step * .08f, b + step * .1f, radius, radius * .84f, leather, 10);
        g.rod(a + step * .18f, a + step * .76f, radius * 1.04f, radius, iron, 10);
        g.rod(a + step * .15f, a + step * .21f, radius * 1.06f, radius * 1.06f, bronze, 10);
        g.rod(a + step * .76f, a + step * .82f, radius, radius * .97f, ochre, 10);
    };
    for (int k = 0; k < 4; k++) {
        float u = k - 1.5f;
        Point joint = palm + Point{u * .039f, .014f, -u * .017f + .034f};
        Point mid = joint + Point{.019f * u, .033f, .072f - .012f * std::abs(u)};
        Point end = mid + Point{-.026f + u * .012f, .04f, .028f - flex};
        Point nail = end + Point{-.028f, .029f, -.022f - flex * .45f};
        Point root = heel + Point{u * .029f, -.039f, .037f};
        g.rod(root, joint, .026f, .024f, iron, 10);
        g.rod(root + Point{0, -.021f, 0}, joint + Point{0, -.022f, 0}, .002f, .001f, flare, 5);
        digit(joint, mid, .022f);
        digit(mid, end, .019f);
        digit(end, nail, .017f);
        g.rod(nail, nail + (nail - end) * .25f, .014f, .009f, leather, 10);
    }
    Point thumb = palm + Point{-.087f, -.04f, -.049f};
    g.rod(heel, thumb, .048f, .031f, leather, 12);
    Point last = thumb + Point{-.043f, .018f, .019f};
    digit(thumb, last, .032f);
    digit(last, last + Point{-.015f, .046f, .024f - flex}, .026f);
    // Filaments wind around the flame, passing between the curled digits.
    for (int j = 0; j < 4; j++) {
        float radius = .052f + .022f * j + .04f * flash;
        Point previous{};
        for (int i = 0; i <= 19; i++) {
            float phase = run.time * (2 + j * .38f) + j * 1.78f + i * .21f;
            Vec d = heading(phase);
            Point next = tip + Point{d.x, .7f * d.y, d.y * (j % 2 ? .66f : -.78f) + .3f * d.x} * radius;
            if (i)
                g.rod(previous, next, .0017f - i * .000064f, .0011f, j ? flare : light, 3);
            previous = next;
        }
    }
    if (flash > 0) {
        g.rod(tip, tip + Point{-.08f, .32f, .06f}, .127f * flash, .022f, light);
        for (int i = 0; i < 9; i++) {
            Vec h = heading(i * tau / 9 + run.time);
            g.rod(tip + Point{0, .04f, 0}, tip + Point{h.x * .24f, .27f, h.y * .26f} * flash, .06f, 0, flare,
                  4);
        }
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
    if (run.pulse > 0)
        g.ring({run.player.x, run.player.y, .24f}, (.45f - run.pulse) * 13, .22f, light);
    if (run.flash > 0) {
        Point hit{run.impact.x, run.impact.y, 1.35f};
        for (int i = 0; i < 12; i++) {
            Vec h = heading(i * tau / 12);
            g.rod(hit, hit + Point{h.x * run.flash * 6, h.y * run.flash * 6, .32f * std::sin(i * 2.f)}, .035f,
                  0, light, 3);
        }
    }
    gauntlet(g, run);
}
} // namespace ashgate
