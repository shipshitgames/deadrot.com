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
void gate(Brush &g) {
    // Work bays with recessed vents, hazard strips, trusses and hot seams.
    g.box({0, 13.2f, 3.8f}, {26, 1, 7.6f}, 0x211c26);
    for (int s : {-1, 1}) {
        float x = float(s);
        for (int i = 0; i < 3; i++) {
            float bay = x * (5.6f + 3.1f * i);
            g.box({bay, 12.55f, 3}, {2.92f, .65f, 6}, 0x43333a);
            g.box({bay, 12.17f, 2.95f}, {2.6f, .2f, 4.6f}, ink);
            for (int j = 0; j < 10; j++)
                g.box({bay, 12.03f, 1.1f + .38f * j}, {2.4f, .12f, .17f}, j == 9 ? flare : 0x49353b);
            g.box({bay, 12, 5.75f}, {2.85f, .28f, .1f}, ochre);
            g.rod({bay - 1.42f, 11.93f, .2f}, {bay - 1.42f, 11.93f, 7.2f}, .18f, .18f, steel);
        }
        g.box({x * 3.4f, 12.05f, 4.1f}, {1.35f, 1.5f, 8.2f}, steel);
        g.box({x * 3.4f, 11.26f, 3.6f}, {.93f, .12f, 7.2f}, ink);
        g.box({x * 3.4f, 11.18f, 3.7f}, {.16f, .1f, 6.6f}, flare);
        for (int i = 0; i < 6; i++)
            g.box({x * 3.4f, 11.08f, 1.45f * i}, {1.48f, .5f, .28f}, 0x553832);
        g.rod({x * 2.85f, 11.45f, 3.7f}, {x * 1.52f, 11.45f, 5.3f}, .54f, .54f, 0x762619);
        g.rod({x * 2.69f, 11.08f, 3.65f}, {x * 1.44f, 11.08f, 5.15f}, .07f, .07f, light);
        g.box({x * 2.69f, 11.06f, 1.83f}, {.13f, .12f, 3.7f}, light);
        g.box({x * 6.4f, 12.5f, 7.2f}, {4.2f, .6f, 2.4f}, ink);
        for (int k = 0; k < 8; k++)
            g.box({x * (4.75f + k * .45f), 12.14f, 7.3f}, {.27f, .04f, 1.58f}, k % 3 ? 0xff5420 : 0x82240d);
        for (int i = 0; i < 4; i++) {
            float px = x * (5.f + 2.6f * i), top = 10.4f + float((i * 3 + s + 6) % 5);
            g.rod({px, 16, 5}, {px, 16, top}, 1.06f, .64f, 0x31222a, 10);
            g.rod({px, 16, top - .78f}, {px, 16, top - .53f}, .75f, .75f, flare);
            g.rod({px, 16, top - .27f}, {px, 16, top}, .85f, .85f, ink);
        }
        for (int k = 0; k < 2; k++) {
            Point prev{0, 12, 8.5f};
            for (int j = 1; j <= 16; j++) {
                float h = j / 16.f;
                Point next{x * 13 * h, 12 - .9f * std::sin(h * 3.14f),
                           8.5f + (3 + k) * h - (3.5f - k) * std::sin(3.14f * h)};
                g.rod(prev, next, .044f, .044f, ink, 4);
                prev = next;
            }
        }
        for (int i = 0; i < 7; i++) {
            float xx = x * (3.25f + i * 1.26f);
            g.face({xx, 10.43f, .014f}, {xx + x * .63f, 10.43f, .014f}, {xx + x * .14f, 11.1f, .014f},
                   {xx - x * .49f, 11.1f, .014f}, 0xd68637);
        }
    }
    g.box({0, 12.36f, 3}, {5.4f, .54f, 6}, ink);
    for (int i = 0; i < 11; i++)
        g.box({0, 11.99f, .21f + i * .43f}, {5.2f, .19f, .36f}, 0x362b35);
    g.box({0, 11.8f, 2.6f}, {.065f, .08f, 5.2f}, flare);
    g.box({0, 11.4f, 5.46f}, {3.6f, .8f, .55f}, 0x7d291d);
    g.box({0, 11, 5.15f}, {3.05f, .12f, .09f}, light);
    // Pyre standard
    g.box({0, 11.83f, 7.65f}, {2.7f, .28f, 4.1f}, 0x991518);
    for (float side : {-1.f, 1.f}) {
        g.tri({0, 11.65f, 9.3f}, {side * 1.04f, 11.65f, 6.62f}, {side * .31f, 11.65f, 7.02f}, rgb(bone));
        g.tri({0, 11.64f, 6.17f}, {side * .45f, 11.64f, 6.94f}, {0, 11.64f, 7.51f}, rgb(flare));
    }
}
} // namespace
void foundry(Mesh &mesh) {
    mesh.clear();
    Brush g{mesh};
    for (int i = -6; i < 6; ++i)
        for (int j = -6; j < 6; ++j) {
            float x = i * 2 + 1.f, y = j * 2 + 1.f;
            g.box({x, y, -.066f}, {1.97f, 1.97f, .13f}, (i + j) % 2 ? 0x42353a : 0x392f34);
            if ((i * 11 + j * 7) % 4 == 0)
                for (int k = 0; k < 6; k++)
                    g.box({x - .55f + k * .22f, y, .002f}, {.1f, .81f, .005f}, ink);
        }
    g.box({0, 0, -.21f}, {25, 25, .2f}, ink);
    for (int i = 0; i < 4; ++i) {
        g.forward = heading(tau * i / 4);
        gate(g);
        for (float x : {-2.36f, 2.36f}) {
            g.box({x, 8, .014f}, {.07f, 7.6f, .01f}, 0xb36934);
            for (int j = 0; j < 8; j++)
                g.box({x * 1.14f, 4.6f + j, .017f}, {.14f, .54f, .012f}, j % 3 ? 0xd28043 : light);
        }
    }
    g.ring({0, 0, .013f}, 4.06f, .11f, 0xb45628);
    g.ring({0, 0, .014f}, 3.82f, .035f, 0xf2a254);
    for (int i = 0; i < 64; i++) {
        g.forward = heading(tau * i / 64);
        g.box({0, 3.55f, .01f}, {.048f, i % 4 ? .17f : .32f, .012f}, i % 4 ? ochre : light);
    }
}
namespace {
void host(Brush g, const Enemy &e, const Run &run) {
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
    Point wrist{.402f, .395f, -.265f}, palm{.343f, .548f, -.201f};
    Point tip{.274f, .67f - .035f * flash, -.16f};
    Point arm{.534f, .162f, -.423f};
    float flex = .009f * std::sin(run.time * 4) + .04f * flash;
    g.rod(arm, wrist, .131f, .074f, ink, 10);
    for (int i = 0; i < 5; i++) {
        float f = i * .19f;
        Point from = arm + (wrist - arm) * f;
        float w = .14f - .061f * f;
        g.rod(from, from + (wrist - arm) * .15f, w, w - .01f, i == 3 ? ochre : 0x344256, 10);
        g.rod(from + (wrist - arm) * .15f, from + (wrist - arm) * .171f, w - .008f, w - .01f,
              i == 1 ? bone : flare, 10);
    }
    g.rod(wrist, palm, .068f, .087f, 0x231d28, 10);
    g.rod(wrist + Point{0, 0, .053f}, palm + Point{0, 0, .041f}, .046f, .06f, 0x465063, 8);
    for (int k = 0; k < 4; k++) {
        float u = k - 1.5f;
        Point knuckle = palm + Point{u * .038f, .029f, -u * .017f + .037f};
        Point mid = knuckle + Point{.019f * u, .044f, .058f + .008f * (1 - std::abs(u))};
        Point end = mid + Point{-.028f + u * .013f, .04f, .019f - flex};
        Point nail = end + Point{-.024f, .024f, -.015f - flex * .45f};
        g.rod(palm, knuckle, .031f, .024f, steel);
        g.rod(knuckle, mid, .023f, .019f, 0x414b58);
        g.rod(mid, end, .02f, .017f, ink);
        g.rod(end, nail, .018f, .012f, 0x434157);
        g.rod(knuckle, knuckle + (mid - knuckle) * .17f, .024f, .024f, flare);
        g.rod(mid, mid + (end - mid) * .11f, .021f, .021f, ochre);
    }
    Point thumb = palm + Point{-.098f, -.031f, -.014f};
    g.rod(palm, thumb, .048f, .028f, ink);
    g.rod(thumb, thumb + Point{-.041f, .062f, .036f - flex}, .029f, .019f, 0x46445a);
    for (int k = 0; k < 3; k++) {
        float radius = .04f + .013f * k + .015f * flash;
        Vec d = heading(run.time * 3 + k * 2.094f);
        Point start = tip + Point{d.x * radius, d.y * radius, .028f * d.y};
        g.rod(start, start + Point{.004f, .003f, .006f}, .008f, .002f, light, 4);
        g.rod(start, tip, .004f, .001f, flare, 4);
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
void actors(Mesh &mesh, const Run &run) {
    mesh.clear();
    Brush g{mesh};
    for (auto &e : run.enemies)
        if (e.alive())
            host(g, e, run);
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
