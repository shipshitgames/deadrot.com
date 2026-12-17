#include "Ashgate.h"
#include "FieldUI.h"
#include "Maps/Routes.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>

using namespace ashgate;
using namespace ashgate::maps;
constexpr auto &map = foundryMap;
constexpr float upper = map.deck();

Run quiet(Location start) {
    Run r;
    r.phase = Phase::Running;
    r.player = start.xy;
    r.feet = start.z;
    r.wave = 3;
    r.nextSpawn = r.nextRush = r.cooldown = 1000;
    return r;
}
// One call simulates at most a fifth of a second, so longer waits take frames.
void wait(Run &r, float seconds) {
    for (int i = 0; i < std::lround(seconds * 60); ++i)
        r.advance(Run::step);
}

void checkPosition(Vec p, float feet, bool boss = false, bool falling = false) {
    assert(std::abs(p.x) <= map.bounds && std::abs(p.y) <= map.bounds);
    assert(feet >= 0 && feet <= upper);
    for (auto block : map.cover)
        assert(!block.box.grow(radius).contains(p));
    if (falling) {
        assert(p.y < map.gallery.box.bottom && feet > 0);
    } else if (feet == upper) {
        auto g = map.gallery.box;
        assert(p.x >= g.left + radius && p.x <= g.right - radius);
        assert(p.y >= g.bottom && p.y <= g.top - radius);
        for (auto rail : map.rails())
            assert(!rail.box.grow(radius).contains(p));
    } else if (feet > 0) {
        auto r = map.ramps[p.x < 0 ? 0 : 1];
        assert(mouth(r, p.x) && r.bottom < p.y && p.y < r.top);
        assert(std::abs(feet - map.slope(r, p.y)) < .00001f);
    } else {
        for (auto r : map.ramps)
            assert(!(p.x > r.left - radius && p.x < r.right + radius &&
                     p.y > r.bottom && p.y < map.gallery.box.top + radius));
        assert(!boss || !map.gallery.box.grow(crownMargin).contains(p));
    }
}

void reach(Location start, Location goal, Host type) {
    Run r = quiet(goal);
    auto &e = r.enemies.front();
    e = {start.xy, type, 100};
    e.feet = start.z;
    int still = 0; // A Host creeping along a wall would still arrive eventually.
    for (int i = 0; i < 3600 && r.hp == 100 && still < 60; ++i) {
        Vec last = e.position;
        r.advance(Run::step);
        checkPosition(e.position, e.feet, type == Host::Crown);
        still = (e.position - last).length() < .2f * Run::step ? still + 1 : 0;
    }
    if (r.hp == 100) {
        std::fprintf(stderr, "Stuck %d from (%g,%g,%g) to (%g,%g,%g) at (%g,%g,%g) via (%g,%g)\n",
                     int(type), start.xy.x, start.xy.y, start.z, goal.xy.x, goal.xy.y, goal.z,
                     e.position.x, e.position.y, e.feet, e.waypoint.x, e.waypoint.y);
        std::abort();
    }
}

template <class Visit> void samples(bool boss, Visit visit) {
    for (int x = -11; x <= 11; ++x)
        for (int y = -11; y <= 11; ++y) {
            Vec p{float(x), float(y)};
            Walls walls(map, boss);
            bool open = true;
            for (int i = 0; i < walls.count; ++i)
                open &= !walls.boxes[i].contains(p);
            if (open)
                visit(Location{p, 0});
            if (map.gallery.box.grow(-radius).contains(p))
                visit(Location{p, upper});
            for (auto r : map.ramps)
                if (mouth(r, p.x) && r.contains(p))
                    visit(Location{p, map.slope(r, p.y)});
        }
}
void clearance() {
    // The preview uses procedural Hosts. Compare their animated silhouettes
    // with the opening as well as the taller 1.033 m Unreal bind pose.
    assert(1.033f * 2.45f + .05f < map.gallery.base);
    assert(1.033f * 3.85f > map.gallery.base);
    Run r = quiet({{0, 3}, 0});
    Mesh mesh;
    actors(mesh, r);
    auto background = mesh.size();
    for (auto type : {Host::Ripper, Host::Hound, Host::Crown}) {
        auto &e = r.enemies.front();
        e = {{0, 0}, type, 100};
        float peak = 0;
        for (int i = 0; i < 64; ++i) {
            r.time = i * .071f;
            e.gait = i * .39269908f;
            e.attack = i % 2 ? 1.15f : 0;
            actors(mesh, r);
            assert(mesh.size() > background);
            for (size_t j = 0; j < mesh.size() - background; ++j) {
                auto p = mesh[j].p;
                peak = std::max(peak, p.z);
                if (p.z >= map.gallery.base)
                    assert(Vec(p.x, p.y).length() + .1f < crownMargin);
            }
        }
        assert((peak > map.gallery.base) == (type == Host::Crown));
    }
}

void routing() {
    int count = 0;
    for (auto type : {Host::Ripper, Host::Hound, Host::Crown}) {
        samples(type == Host::Crown, [&](Location start) {
            reach(start, {{0, -4}, 0}, type);
            reach(start, {{0, 6}, upper}, type);
            count += 2;
        });
        samples(false, [&](Location goal) {
            reach({{0, 10.75f}, 0}, goal, type);
            ++count;
        });
        reach({{-7, 6}, upper}, {{0, 6.65f}, 0}, type);
        reach({{7, 5.6f}, upper}, {{-7, 5.6f}, upper}, type);
        reach({{-5, 2.5f}, 0}, {{4, 2.5f}, 0}, type);
        reach({{0, -6}, 0}, {{5.4f, 6.65f}, 0}, type);
        // From inside one ramp mouth, across the gallery, to the other ramp.
        for (int side : {0, 1})
            for (float inset : {.35f, 1.f})
                for (float depth : {.01f, .15f, .29f}) {
                    auto from = map.ramps[side], to = map.ramps[1 - side];
                    float x = side ? from.left + inset : from.right - inset;
                    Vec goal = to.north() - Vec{0, .1f};
                    reach({{x, from.top + depth}, upper}, {goal, map.slope(to, goal.y)}, type);
                    ++count;
                }
        reach({{0, 6}, upper}, {{-6.75f, -2}, map.slope(map.ramps[0], -2)}, type);
    }
    std::printf("%d routes reached contact\n", count + 15);
}

void damage(Location player, Location host, bool visible, bool contact) {
    checkPosition(player.xy, player.z);
    checkPosition(host.xy, host.z);
    Run r = quiet(player);
    auto &e = r.enemies.front();
    e = {host.xy, Host::Ripper, 20};
    e.feet = host.z;
    Vec d = host.xy - player.xy;
    r.yaw = std::atan2(d.x, d.y);
    assert(d.length() < 5);
    assert((r.target() == 0) == visible);
    r.cooldown = 0;
    r.advance(Run::step);
    assert(r.shots == int(visible));
    assert(e.health == (visible ? 18 : 20));
    if (visible)
        assert(r.impactHeight == host.z + 1.35f && (r.impact - host.xy).length() == 0);
    assert(r.hp == (contact ? 91 : 100));
    r.nova();
    assert(e.health == (visible ? 10 : 20));
}
void combat() {
    // At both corners the bodies are within melee range, even when occluded.
    damage({{-2.29f, 1.6f}, 0}, {{-3, 2.31f}, 0}, false, false);
    damage({{-2.29f, 1.6f}, 0}, {{-2.29f, 2.31f}, 0}, true, true);
    damage({{2.69f, 1.7f}, 0}, {{3.4f, 2.41f}, 0}, false, false);
    damage({{2.69f, 1.7f}, 0}, {{2.69f, 2.41f}, 0}, true, true);
    damage({{0, 6}, 0}, {{.35f, 6}, upper}, false, false);
    damage({{0, 6}, upper}, {{.35f, 6}, 0}, false, false);
    damage({{0, 6}, 0}, {{.35f, 6}, 0}, true, true);
    damage({{0, 6}, upper}, {{.35f, 6}, upper}, true, true);
    float slope = map.slope(map.ramps[0], 5.1f);
    damage({{-5.19f, 5.1f}, 0}, {{-6.25f, 5.1f}, slope}, false, false);
    damage({{-5.85f, 5.1f}, slope}, {{-6.25f, 5.1f}, slope}, true, true);
    damage({{0, 6.0f}, upper}, {{0, 1.5f}, 0}, true, false);
    damage({{0, 1.5f}, 0}, {{0, 6.0f}, upper}, true, false);
    // Directly below the drop the Host is in view and within flat melee range.
    damage({{0, 5.65f}, upper}, {{0, 4.9f}, 0}, true, false);
    assert(!clearLine({{-9, 3}, 1.5f}, {{-5, 3}, 1.5f}));
    assert(clearLine({{-9, 3}, 2.5f}, {{-5, 3}, 2.5f}));
    assert(!clearLine({{3, 6}, upper + .5f}, {{3, 4}, upper + .5f}));
    assert(clearLine({{0, 6}, upper + .5f}, {{0, 4}, upper + .5f}));
    assert(!clearLine({{0, 6}, 3.9f}, {{0, 6}, 1.1f}));
    assert(clearLine({{0, 9}, 2.59f}, {{0, 3}, 2.59f}));
    assert(!clearLine({{0, 9}, 3.85f}, {{0, 3}, 1.1f}));
    // The piers close both ends of the passage below the gallery.
    assert(!clearLine({{-8.5f, 6.6f}, 1}, {{-4, 6.6f}, 1}));
    assert(!clearLine({{4, 6.6f}, 1}, {{8.5f, 6.6f}, 1}));
    // Visible, but outside a sphere of radius 5.5.
    Run r = quiet({{0, 5.9f}, upper});
    r.enemies[0] = {{0, .7f}, Host::Ripper, 6};
    r.yaw = 3.14159f;
    assert(r.target() == 0);
    r.nova();
    assert(r.enemies[0].alive());
}
// Automatic casting reaches the other level at the resting pitch, so a phone
// never needs to look up or down. Manual casting has to aim at the Host.
void aiming() {
    for (bool above : {false, true}) {
        Location high{{0, 6}, upper}, low{{0, 1.5f}, 0};
        Run r = quiet(above ? high : low);
        auto &e = r.enemies.front();
        e = {above ? low.xy : high.xy, Host::Ripper, 20};
        e.feet = above ? 0 : upper;
        r.yaw = above ? 3.14159f : 0;
        assert(r.target() == 0);
        r.options.automatic = false;
        r.firing = true;
        r.cooldown = 0;
        r.advance(Run::step);
        assert(r.shots == 1 && e.health == 20);
        float rise = e.feet + 1.35f - (r.feet + 1.53f);
        r.pitch = std::atan2(rise, 4.5f) + .05515f;
        r.cooldown = 0;
        r.advance(Run::step);
        assert(r.shots == 2 && e.health == 18 && r.impactHeight == e.feet + 1.35f);
        r.pitch = -r.pitch;
        assert(r.target() < 0);
    }
}
void movement() {
    for (auto ramp : map.ramps) {
        Run r = quiet({ramp.south() - Vec{0, .6f}, 0});
        FieldUI ui;
        ui.press(r, 1, {125, 220});
        ui.drag(r, 1, {125, 120});
        assert(r.move.y == 1);
        for (int i = 0; i < 160 && r.feet != upper; ++i) {
            float before = r.feet;
            r.advance(Run::step);
            assert(r.feet >= before && r.feet - before < .10f);
            checkPosition(r.player, r.feet);
        }
        assert(r.feet == upper);
        ui.release(r, 1);
        r.yaw = 3.14159f;
        r.move = {0, 1};
        for (int i = 0; i < 160 && r.feet != 0; ++i) {
            float before = r.feet;
            r.advance(Run::step);
            assert(r.feet <= before && before - r.feet < .10f);
            checkPosition(r.player, r.feet);
        }
        assert(!r.feet && r.player.y <= ramp.bottom);
    }
    Run r = quiet({{0, 5.7f}, upper});
    r.move = {0, -1};
    r.advance(Run::step);
    assert(r.fallSpeed > 0 && r.feet == upper);
    r.move = {0, 1};
    int steps = 0;
    while (r.feet && ++steps < 50) {
        float last = r.feet;
        r.advance(Run::step);
        assert(r.feet < last && r.player.y < map.gallery.box.bottom);
    }
    assert(steps > 15 && !r.feet && !r.fallSpeed && r.hp == 100);
    wait(r, 1);
    assert(r.player.y > 8 && !r.feet);
    r.start();
    r.move = {0, 1};
    r.advance(.2f);
    r.yaw = -.3f;
    r.nova();
    assert(r.player.y > -4 && r.recharge > 0);

    samples(false, [](Location start) {
        for (int i = 0; i < 16; ++i) {
            Location pos = start;
            float fall = 0;
            Vec push = heading(i * .39269908f) * (4.4f * Run::step);
            for (int tick = 0; tick < 320; ++tick) {
                Location old = pos;
                walk(pos.xy, pos.z, push, false, &fall);
                checkPosition(pos.xy, pos.z, false, fall > 0);
                assert((old.xy - pos.xy).length() < .074f);
                if (pos.z > old.z) {
                    auto ramp = map.ramps[pos.xy.x < 0 ? 0 : 1];
                    assert(mouth(ramp, pos.xy.x) && old.xy.y < ramp.top && pos.xy.y >= ramp.bottom);
                }
            }
        }
    });
    // Preserve the component parallel to a wall, then walk clear of it.
    r = quiet({{-2.2f, 0}, 0});
    r.move = {-1, 1};
    wait(r, .3f);
    assert(r.player.x == -2.3f && r.player.y > 1.5f);
    wait(r, .35f);
    assert(r.player.x < -2.7f && r.player.y > 3);
}
void climb(Run &r, int tick) {
    Vec wish = tick < 50 ? Vec{1, 0} : tick < 130 ? Vec{0, 1} : tick < 185 ? Vec{-1, 0} : Vec{};
    r.move = {wish.dot(r.facing().right()), wish.dot(r.facing())};
}
void flank() {
    Run r;
    r.start();
    r.cooldown = 100;
    r.hp = 10000;
    int warning = -1;
    bool encounter = false, arrived = false, east = false, pincer = false;
    for (int i = 0; i < 1450; ++i) {
        climb(r, i);
        r.advance(Run::step);
        if (r.warning.remaining > 0) {
            assert(r.feet == upper && r.warning.pincer == (r.rushes > 0));
            if (warning < 0) {
                warning = i;
                assert(r.warning.remaining >= 1.2f);
                Run escape = r;
                escape.move = {0, -1};
                wait(escape, 1);
                assert(!escape.feet && escape.player.y < 2.2f);
                wait(escape, 1);
                for (auto &e : escape.enemies)
                    assert(!e.rush);
                assert(!escape.rushes && escape.perch < r.perch);
            }
        }
        int lane = 0, climbing = 0;
        for (auto &e : r.enemies) {
            pincer |= e.rush && e.via == 1 && e.feet > 0 && e.feet < upper && e.position.x > 0;
            if (e.via == 0) {
                assert(e.rush && warning >= 0 && i - warning >= 72 && e.type == Host::Hound);
                if (!arrived) {
                    assert((e.position - map.gates[West].center).length() < 1);
                    arrived = true;
                }
                if (e.feet > 0 && e.feet < upper && e.position.x < 0)
                    ++climbing;
            }
            if (e.via == 1 && !e.rush) {
                if (e.feet > 0 && e.feet < upper && e.position.x > 0)
                    east = true;
                if (!e.feet && std::abs(e.position.x) < 2 && std::abs(e.position.y) < 2 &&
                    clearLine({r.player, upper + 1.53f}, {e.position, 1.35f}))
                    ++lane;
            }
        }
        encounter |= (lane >= 1 || east) && climbing >= 2;
    }
    assert(arrived && encounter && east && pincer && r.rushes > 1);
}

void crowds() {
    for (bool high : {false, true}) {
        Run r = quiet(high ? Location{{3, 6.0f}, upper} : Location{{-5, .5f}, 0});
        r.hp = 10000;
        for (int i = 0; i < Run::capacity; ++i) {
            Vec p = high ? Vec{1 + i % 8 * .29f, 6.0f + i / 8 * .32f}
                         : Vec{-2.28f + i / 8 * .31f, i % 8 * .3f - .8f};
            auto &e = r.enemies[i];
            e = {p, i % 2 ? Host::Ripper : Host::Hound, 100};
            e.feet = r.feet;
        }
        for (int i = 0; i < 1800; ++i) {
            if (i == 600) {
                r.player = high ? Vec{3, 7.2f} : Vec{0, 6};
                r.feet = upper;
            }
            if (i == 1200) {
                r.player = {0, 6};
                r.feet = 0;
            }
            r.advance(Run::step);
            for (auto &e : r.enemies) {
                assert(e.alive());
                checkPosition(e.position, e.feet);
            }
        }
        assert(r.hp < 10000);
        wait(r, 45);
        for (auto &e : r.enemies) {
            checkPosition(e.position, e.feet);
            assert(!e.feet && (e.position - r.player).length() < 4);
        }
    }
}
void arrivals() {
    // A rush keeps its announced gate, even for a player on the ramp beside it.
    for (int side : {0, 1}) {
        auto ramp = map.ramps[side];
        float x = side ? ramp.right - radius : ramp.left + radius;
        float y = side ? ramp.bottom + .01f : 0;
        Run r = quiet({{x, y}, map.slope(ramp, y)});
        r.hp = 10000;
        r.rushes = side;
        r.nextRush = 0;
        wait(r, 1.2f);
        assert(!r.rushes || side);
        while (r.rushes == side)
            r.advance(Run::step);
        int count[2] = {};
        for (auto &e : r.enemies)
            if (e.rush) {
                ++count[e.via];
                assert((e.position - map.gates[e.via ? East : West].center).length() < 2);
            }
        assert(count[0] == 2 && count[1] == 2 * side);
    }
    // Each planned arrival climbs its own ramp, also when the other is nearer.
    for (int side : {0, 1}) {
        Run r = quiet({{side ? -7.f : 7.f, 7}, upper});
        auto &e = r.enemies[0];
        e = {{side ? -2.f : 2.f, -6}, Host::Hound, 100};
        e.via = side;
        while (!e.feet && r.hp == 100)
            r.advance(Run::step);
        assert(e.feet > 0 && (e.position.x > 0) == bool(side));
    }
}
void spawns() {
    for (auto gate : map.gates) {
        Run r = quiet({gate.center, 0});
        for (int i = 0; i < 8; ++i) {
            r.nextSpawn = 0;
            r.advance(Run::step);
            auto &e = r.enemies[i];
            assert(e.alive() && (e.position - r.player).length() > 3.9f);
            bool atGate = false;
            for (auto g : map.gates)
                atGate |= (g.center - e.position).length() < .1f;
            assert(atGate);
            checkPosition(e.position, e.feet);
        }
        for (auto &e : r.enemies)
            e.health = 100;
        r.time = 29.99f;
        r.wave = 2;
        r.advance(Run::step);
        auto &boss = r.enemies.back();
        assert(boss.type == Host::Crown && boss.health == Run::bossHealth && r.wave == 3);
        assert((boss.position - r.player).length() > 4);
        checkPosition(boss.position, boss.feet, true);
    }
}
// A fallible player: turns at 4 rad/s toward the nearest visible Host and uses
// Nova when crowded. Leaving drops through the gap on the given warning, then
// backs away from whatever follows.
Run fight(Location start, int upgrade, int leaveOn = 0) {
    Run r;
    r.start();
    r.player = start.xy;
    r.feet = start.z;
    int warnings = 0;
    bool warned = false, leaving = false;
    for (int i = 0; i < 5400 && r.phase != Phase::Cleared && r.phase != Phase::Lost; ++i) {
        if (r.phase == Phase::Draft)
            r.choose(upgrade);
        Vec near{0, 100};
        for (auto &e : r.enemies) {
            Vec d = e.position - r.player;
            if (e.alive() && d.length() < near.length() &&
                clearLine({r.player, r.feet + 1.53f}, {e.position, e.feet + 1.35f}))
                near = d;
        }
        if (near.length() < 100) {
            float turn = std::remainder(std::atan2(near.x, near.y) - r.yaw, 6.2831853f);
            r.yaw += std::clamp(turn, -4 * Run::step, 4 * Run::step);
        }
        if (near.length() < 2.5f)
            r.nova();
        bool warning = r.warning.remaining > 0;
        warnings += warning && !warned;
        warned = warning;
        leaving |= warnings && warnings == leaveOn;
        Vec wish{};
        if (leaving && r.feet)
            wish = (Vec{0, std::abs(r.player.x) > .6f ? 6.65f : 3.f} - r.player).unit();
        else if (leaving && near.length() < 3.5f)
            wish = (near.unit() * -1 + near.unit().right() * -.7f).unit();
        r.move = {wish.dot(r.facing().right()), wish.dot(r.facing())};
        r.advance(Run::step);
        checkPosition(r.player, r.feet, false, r.fallSpeed > 0);
    }
    return r;
}
void pressure() {
    for (int upgrade : {0, 1}) {
        Run low = fight({{0, -4}, 0}, upgrade);
        assert(low.phase == Phase::Cleared && low.wave == 3 && low.level > 1 && !low.rushes);
        for (int leaveOn : {1, 2}) {
            Run away = fight({{0, 6.65f}, upper}, upgrade, leaveOn);
            std::printf("Left the gallery on warning %d with upgrade %d: %d HP after %.2fs\n",
                        leaveOn, upgrade, away.hp, away.time);
            assert(away.phase == Phase::Cleared && away.hp >= 70 && !away.feet);
        }
        for (Vec post : {Vec{0, 6.65f}, Vec{0, 5.75f}, Vec{-7, 7.3f}, Vec{7, 7.3f}, Vec{-6.6f, 5.5f},
                         Vec{-6.6f, 3}, Vec{6.77f, 5.5f}, Vec{6.77f, 3.5f}}) {
            // One run hinges on single hits, so judge a post by nine nearby ones.
            float feet = post.y < map.gallery.box.bottom ? map.slope(map.ramps[post.x > 0], post.y) : upper;
            int hp = 0;
            for (int i = -4; i <= 4; ++i) {
                Run camper = fight({post + Vec{i * .05f, 0}, feet}, upgrade);
                assert(camper.rushes >= 2);
                hp += camper.hp;
            }
            std::printf("Held (%g,%g) with upgrade %d: %d HP on average\n", post.x, post.y, upgrade, hp / 9);
            assert(hp / 9 <= 30);
        }
        // No spot along either ramp may be a safe post.
        for (auto ramp : map.ramps)
            for (float x = ramp.left + .35f; x < ramp.right - radius; x += .5f)
                for (float y = ramp.bottom + .5f; y < ramp.top; y += .6f) {
                    Run camper = fight({{x, y}, map.slope(ramp, y)}, upgrade);
                    assert(camper.phase == Phase::Lost);
                }
    }
}
void stall() {
    for (float seconds : {.2f, 1.f, 3600.f}) {
        Run r;
        r.start();
        r.advance(seconds);
        assert(std::abs(r.time - .2f) < .0001f);
        r.advance(0);
        r.advance(-1);
        r.advance(NAN);
        assert(std::abs(r.time - .2f) < .0001f);
    }
}

void slicing() {
    Run a;
    a.start();
    a.cooldown = 100;
    a.hp = 10000;
    Run b = a;
    for (int i = 0; i < 240; ++i) {
        climb(a, i * 10);
        if (i == 93 || i == 94)
            a.move = {0, -1};
        b.move = a.move;
        for (int j = 0; j < 10; ++j)
            a.advance(Run::step);
        b.advance(.01f);
        b.advance(.09f);
        b.advance(4 * Run::step);
        if (i == 80)
            assert(a.feet == upper);
        if (i == 94)
            assert(a.fallSpeed > 0 && a.feet < upper);
        assert(a.time == b.time && a.phase == b.phase && a.hp == b.hp && a.wave == b.wave);
        assert(a.feet == b.feet && a.fallSpeed == b.fallSpeed && !(a.player - b.player).length());
        assert(a.warning.remaining == b.warning.remaining && a.spawned == b.spawned);
        assert(a.warning.pincer == b.warning.pincer && a.rushes == b.rushes && a.perch == b.perch);
        for (int j = 0; j < Run::capacity; ++j) {
            auto &e = a.enemies[j], &f = b.enemies[j];
            assert(!(e.position - f.position).length() && e.feet == f.feet && e.type == f.type);
            assert(e.attack == f.attack && e.health == f.health && e.gait == f.gait);
            assert(e.via == f.via && e.rush == f.rush);
        }
    }
}
int main() {
    clearance();
    combat();
    aiming();
    movement();
    routing();
    crowds();
    flank();
    arrivals();
    spawns();
    pressure();
    stall();
    slicing();
    std::puts("Ashgate map checks passed");
}
