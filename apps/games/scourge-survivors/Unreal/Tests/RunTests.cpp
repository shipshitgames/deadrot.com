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
int main() {
    checkTouch();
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
