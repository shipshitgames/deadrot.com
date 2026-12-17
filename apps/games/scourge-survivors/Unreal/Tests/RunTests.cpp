#include "Ashgate.h"
#include "FieldUI.h"
#include <cassert>
#include <cstdio>
using namespace ashgate;
void checkTouch() {
    Run r;
    FieldUI ui;
    ui.press(r, 1, {165, 300});
    assert(r.phase == Phase::Running);
    ui.press(r, 2, {125, 220});
    ui.press(r, 3, {545, 150});
    ui.drag(r, 2, {125, 120});
    ui.drag(r, 3, {613, 150});
    assert(r.move.y == 1 && r.yaw > 0);
    ui.release(r, 3);
    assert(r.move.y == 1 && ui.look == -1);
    ui.press(r, 4, {770, 32});
    assert(r.phase == Phase::Paused && ui.stick == -1 && r.move.length() == 0);
    ui.press(r, 1, {165, 300});
    ui.press(r, 4, {747, 300});
    assert(r.recharge > 0);
    r.xp = r.required();
    r.advance(Run::step);
    assert(r.phase == Phase::Draft);
    ui.press(r, 3, {20, 180});
    assert(r.phase == Phase::Draft);
    for (int choice = 0; choice < 3; choice++) {
        Run copy = r;
        copy.hp = 45;
        ui.press(copy, 2, {173.f + choice * 245, 180});
        assert(copy.phase == Phase::Running);
        if (choice == 0)
            assert(copy.power == 4);
        if (choice == 1)
            assert(copy.interval < r.interval);
        if (choice == 2)
            assert(copy.hp == 85 && copy.recharge == 0);
    }
}
void checkFighters() {
    // Every card must be reachable on the narrowest and the widest iPhone.
    for (auto [width, inset] : {std::pair{693.f, 24.f}, {847.f, 60.f}}) {
        Run r;
        FieldUI ui;
        ui.width = width;
        ui.inset = inset;
        for (int i = 0; i < 4; ++i) {
            ui.layout(r, 0);
            int seen = 0;
            for (auto &item : ui.items)
                if (item.kind == Element::Image && item.text == roster[i].name) {
                    assert(item.x >= inset && item.x + item.w <= width - inset);
                    assert(item.x > inset + 12 + 237 && item.y + item.h < 274);
                    ui.press(r, 1, {item.x + item.w * .5f, item.y + item.h * .5f});
                    ++seen;
                    break;
                }
            assert(seen == 1 && r.phase == Phase::Ready && r.options.fighter == i);
        }
        ui.press(r, 1, {inset + 100, 300});
        assert(r.phase == Phase::Running && r.hp == 110);
    }
    auto play = [](int fighter) {
        Run r;
        r.options.fighter = fighter;
        r.start();
        for (auto &e : r.enemies)
            e.health = 0;
        r.nextSpawn = r.nextRush = 1000;
        return r;
    };
    auto hurt = [&](int fighter) {
        Run r = play(fighter);
        r.options.automatic = false;
        r.enemies[0] = {r.player, Host::Ripper, 6};
        r.advance(Run::step);
        return r.fighter().health - r.hp;
    };
    assert(hurt(0) == 9 && hurt(1) == 8 && hurt(2) == 9 && hurt(3) == 9);
    auto stride = [&](int fighter) {
        Run r = play(fighter);
        Vec from = r.player;
        r.move = {0, 1};
        r.advance(.1f);
        return (r.player - from).length();
    };
    assert(stride(1) < stride(0) && stride(0) < stride(2) && stride(3) == stride(0));
    Run patch = play(3);
    patch.hp = 50;
    for (int i = 0; i < 241; ++i)
        patch.advance(Run::step);
    assert(patch.hp == 52);
    patch.hp = 109;
    for (int i = 0; i < 600; ++i)
        patch.advance(Run::step);
    assert(patch.hp == 110);
    auto wound = [&](int shots) {
        Run r = play(2);
        r.shots = shots;
        r.enemies[0] = {r.player + r.facing() * 4, Host::Ripper, 6};
        r.advance(Run::step);
        return 6 - r.enemies[0].health;
    };
    assert(wound(4) == 2 && wound(5) == 4);
    Run heal = play(1);
    heal.phase = Phase::Draft;
    heal.hp = 120;
    heal.choose(2);
    assert(heal.hp == 145);
}
void checkGeometry() {
    Run r;
    r.start();
    Mesh m;
    foundry(m);
    auto valid = [&] {
        assert(!m.empty() && m.size() % 3 == 0);
        for (auto &v : m) {
            assert(std::isfinite(v.p.x + v.p.y + v.p.z));
            assert(std::isfinite(v.color.x + v.color.y + v.color.z));
        }
    };
    valid();
    r.nova();
    r.advance(.05f);
    actors(m, r);
    valid();
    const auto fullSize = m.size();
    actors(m, r, true);
    valid();
    assert(m.size() < fullSize);
    FieldUI ui;
    ui.desktop = true;
    ui.layout(r, 0);
    for (const auto &item : ui.items)
        assert(item.kind != Element::Circle || item.w < 40);
    ui.desktop = false;
    ui.layout(r, 0);
    assert(std::any_of(ui.items.begin(), ui.items.end(),
                       [](const Item &item) { return item.kind == Element::Circle && item.w >= 40; }));
    for (Phase phase :
         {Phase::Ready, Phase::Running, Phase::Draft, Phase::Lost, Phase::Cleared, Phase::Paused}) {
        r.phase = phase;
        ui.layout(r, 0);
        assert(!ui.items.empty());
    }
}
void checkCannon() {
    Run r;
    FieldUI ui;
    ui.press(r, 1, {165, 350});
    assert(ui.settings);
    for (int i = 0; i < 4; ++i)
        ui.press(r, 1, {660, 133.f + 50 * i});
    assert(r.options.fighter == 0);
    assert(!r.options.automatic && r.options.sensitivity == 3 && r.options.brightness == 2 &&
           r.options.reducedMotion);
    // Desktop indicators stack at the right edge, including on narrow viewports.
    FieldUI desktop;
    desktop.desktop = true;
    Run firing;
    firing.start();
    for (float width : {693.f, 844.f}) {
        desktop.width = width;
        desktop.layout(firing, 0);
        int rings = 0;
        for (const auto &item : desktop.items)
            if (item.kind == Element::Arc) {
                assert(item.x + item.w == width - desktop.inset - 12);
                assert(item.y == (rings == 0 ? 300 : 224));
                ++rings;
            }
        assert(rings == 2);
    }
    // The imported mesh and muzzle effects share one pitch-aware pose.
    Mesh effects;
    CannonPose pose;
    firing.pitch = .7f;
    firing.lastCast = firing.time - firing.interval * .14f;
    firing.shots = 1;
    actors(effects, firing, true, &pose);
    assert(pose.left > .99f && pose.right == 0 && pose.axis.z > .5f);
    assert(std::abs(pose.axis.dot(pose.top)) < .0001f);
    firing.shots = 2;
    actors(effects, firing, true, &pose);
    assert(pose.right > .99f && pose.left == 0);
    firing.lastCast = -10;
    firing.pulse = .45f;
    actors(effects, firing, true, &pose);
    assert(pose.left == 1 && pose.right == 1);
    auto settings = r.options;
    r.start();
    assert(r.options == settings && r.target() >= 0);
    r.advance(.1f);
    assert(r.shots == 0);
    ui.press(r, 1, {655, 300});
    ui.press(r, 2, {535, 190});
    ui.drag(r, 2, {535, 30});
    assert(r.firing && r.pitch > 1 && r.target() == -1);
    r.advance(Run::step);
    assert(r.shots == 1 && r.flash == 0 && r.lastCast == r.time);
    ui.drag(r, 2, {535, 190});
    assert(r.target() >= 0);
    ui.release(r, 2);
    assert(r.firing);
    ui.cancel(r);
    assert(!r.firing);
    r.start();
    r.options.reducedMotion = false;
    for (int i = 0; i < 3; i++) {
        r.phase = Phase::Draft;
        r.choose(i);
        assert(r.augments[i] == 1 && r.lastAugment == i && r.attuned == r.time);
        Mesh raised, rest;
        Run copy = r;
        copy.time += .58f;
        actors(raised, copy, true);
        copy.time += 1;
        actors(rest, copy, true);
        assert(raised.size() > rest.size() && raised.size() < 24000);
        for (auto &v : raised)
            assert(std::isfinite(v.p.x + v.p.y + v.p.z));
    }
    r.start();
    assert(r.augments[0] + r.augments[1] + r.augments[2] == 0);
    r.advance(.2f);
    assert(r.enemies[0].movement > .8f && r.enemies[0].gait > 0);
    r.look(0, 200);
    assert(r.pitch <= 1.12f);
    r.look(0, -200);
    assert(r.pitch >= -.97f);
}
void checkGallery() {
    constexpr auto &map = maps::foundryMap;
    Run r;
    r.phase = Phase::Running;
    r.options.reducedMotion = true;
    r.feet = map.deck();
    r.player = {0, map.gallery.box.bottom + .5f};
    assert(std::abs(eye(r) - r.feet - 1.53f) < .00001f);
    Mesh mesh;
    // The effect positions and the glove must follow the player vertically.
    r.pulse = .25f;
    r.flash = .09f;
    r.impact = map.ramps[0].north();
    r.impactHeight = map.deck() + .82f;
    actors(mesh, r, true);
    int ring = 0, sparks = 0, glove = 0;
    for (const auto &v : mesh) {
        Vec xy{v.p.x, v.p.y};
        if (v.finish == Finish::Glove) {
            assert(std::abs(v.p.z - eye(r)) < .4f);
            ++glove;
        } else if (std::abs(v.p.z - r.feet - .24f) < .00001f && (xy - r.player).length() > 2.5f)
            ++ring;
        else if ((xy - r.impact).length() < .00001f && std::abs(v.p.z - r.impactHeight) < .00001f)
            ++sparks;
    }
    assert(ring && sparks && glove);
    r.pulse = r.flash = 0;
    auto &e = r.enemies.front();
    e.health = 10;
    for (auto ramp : map.ramps) {
        for (float y : {ramp.bottom - .15f, ramp.bottom + .1f, (ramp.bottom + ramp.top) * .5f,
                        ramp.top - .1f, ramp.top + .15f}) {
            e.position = {ramp.south().x, y};
            e.feet = std::clamp(map.slope(ramp, y), 0.f, map.deck());
            actors(mesh, r, true);
            int count = 0;
            for (const auto &v : mesh) {
                if (v.finish != Finish::Shadow)
                    continue;
                float z = std::clamp(map.slope(ramp, v.p.y), 0.f, map.deck());
                assert(v.p.z > z && v.p.z < z + .025f);
                ++count;
            }
            assert(count > 0);
        }
    }
    e.feet = 0;
    e.position = r.player;
    actors(mesh, r, true);
    for (const auto &v : mesh)
        if (v.finish == Finish::Shadow)
            assert(v.p.z < .025f);
    FieldUI ui;
    ui.width = 680;
    for (bool pincer : {false, true}) {
        r.warning = {.75f, pincer};
        ui.layout(r, 0);
        auto shown = [&](const char *name) {
            return std::any_of(ui.items.begin(), ui.items.end(), [&](const Item &i) {
                return i.text == name && i.y > 50 && i.y < 100;
            });
        };
        assert(shown("WEST RUSH") && shown("EAST RUSH") == pincer);
        actors(mesh, r, true);
        bool west = false, east = false;
        for (const auto &v : mesh)
            if (v.finish == Finish::Signal) {
                west |= v.p.x < map.gates[maps::West].center.x;
                east |= v.p.x > map.gates[maps::East].center.x;
            }
        assert(west && east == pincer);
    }
}
int main() {
    checkGallery();
    checkCannon();
    checkTouch();
    checkFighters();
    checkGeometry();
    Run r;
    r.advance(1);
    assert(r.time == 0);
    r.start();
    Run other = r;
    for (int i = 0; i < 60; ++i)
        r.advance(Run::step);
    for (int i = 0; i < 30; ++i)
        other.advance(2 * Run::step);
    assert(r.shots == other.shots && r.kills == other.kills && r.time == other.time);
    assert(r.kills == 1);
    r.pause();
    float t = r.time;
    r.advance(1);
    assert(r.time == t);
    r.start();
    r.nova();
    assert(r.recharge > 0);
    r.advance(.1f);
    float cooldown = r.recharge;
    r.nova();
    assert(r.recharge == cooldown);
    for (int i = 0; i < 6000; i++) {
        r.advance(Run::step);
        if (r.phase == Phase::Draft)
            r.choose(1);
    }
    assert(r.phase == Phase::Lost);
    r.start();
    assert(r.hp == 100 && r.kills == 0);
    for (int i = 0; i < 5400 && r.phase != Phase::Cleared; i++) {
        if (r.phase == Phase::Draft) {
            t = r.time;
            r.advance(.1f);
            assert(t == r.time);
            r.choose(0);
        }
        float nearest = 100;
        for (auto &e : r.enemies)
            if (e.alive()) {
                Vec delta = e.position - r.player;
                if (delta.length() < nearest) {
                    r.yaw = std::atan2(delta.x, delta.y);
                    nearest = delta.length();
                }
            }
        if (nearest < 3)
            r.nova();
        r.advance(Run::step);
    }
    std::printf("Wave %d, level %d, %d kills after %.2fs\n", r.wave, r.level, r.kills, r.time);
    assert(r.phase == Phase::Cleared && r.wave == 3 && r.level > 1);
}
