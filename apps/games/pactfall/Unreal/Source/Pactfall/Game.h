#pragma once
#include "Field.h"
namespace field {
struct Pactfall : Round {
    static constexpr auto category = "LANE SIEGE", action = "LEAD ASSAULT",
                          goal = "Break through and bring down the keep.";
    static constexpr auto name = "PACTFALL",
                          hint = "Hold to advance or retreat. Tap BURST to clear nearby Wardens.";
    static constexpr auto accent = fire;
    struct Unit {
        float x = 0;
        int hp = 0, side = 1;
        float cooldown = 0;
    };
    Unit units[24] = {{110, 12, 1}, {890, 12, -1}};
    int keep[2] = {25, 25};
    float wave = 0, burst = 0, respawn[2] = {};
    void update(float dt, Touch t) {
        wave -= dt;
        burst -= dt;
        if (wave <= 0) {
            for (int s = 0; s < 2; s++)
                for (int i = 2 + s; i < 24; i += 2)
                    if (units[i].hp <= 0) {
                        units[i] = {s ? 890.f : 110.f, 4, s ? -1 : 1};
                        break;
                    }
            wave = 3;
        }
        if (t.tap && t.y > 375 && units[0].hp > 0 && burst <= 0) {
            for (auto &u : units)
                if (u.side < 0 && std::abs(u.x - units[0].x) < 145 && u.hp > 0)
                    u.hp -= 6;
            burst = 6;
        }
        for (int i = 0; i < 24; i++) {
            auto &a = units[i];
            if (a.hp <= 0) {
                if (i < 2 && (respawn[i] += dt) >= 5) {
                    a = {i ? 890.f : 110.f, 12, i ? -1 : 1};
                    respawn[i] = 0;
                }
                continue;
            }
            a.cooldown -= dt;
            Unit *target = nullptr;
            float dist = 65;
            for (auto &b : units)
                if (b.hp > 0 && a.side != b.side && std::abs(a.x - b.x) < dist) {
                    dist = std::abs(a.x - b.x);
                    target = &b;
                }
            int enemy = a.side > 0 ? 1 : 0;
            bool siege = std::abs(a.x - (enemy ? 925 : 75)) < 65;
            if ((target || siege) && a.cooldown <= 0) {
                a.cooldown = .7f;
                if (target) {
                    target->hp -= i < 2 ? 2 : 1;
                    if (target->hp <= 0 && a.side > 0)
                        score += 5;
                } else if (--keep[enemy] <= 0) {
                    finish(enemy == 1);
                    return;
                }
            }
            if (i == 0) {
                if (t.held && t.y <= 375)
                    a.x += std::clamp(t.x - a.x, -160 * dt, 160 * dt);
            } else if (!target && !siege)
                a.x += a.side * (i == 1 ? 85 : 55) * dt;
            a.x = std::clamp(a.x, 80.f, 920.f);
        }
    }
    void paint(Screen &d) const {
        d.box(65, 234, 870, 82, steel);
        for (int i = 0; i < 2; i++) {
            d.box(60 + i * 845, 175, 35, 142, i ? mint : fire);
            d.bar(65 + i * 650, 91, 220, keep[i] / 25.f, i ? mint : fire);
        }
        for (int i = 0; i < 24; i++) {
            auto a = units[i];
            if (a.hp <= 0)
                continue;
            int y = i < 2 ? 250 : 304;
            d.soldier(a.x, y, a.side > 0 ? fire : mint, i < 2 ? 1.6f : .8f);
            d.bar(a.x - 19, y - (i < 2 ? 84 : 48), 38, float(a.hp) / (i < 2 ? 12 : 4), bone);
        }
        d.text(65, 407, 23, units[0].hp > 0 ? "MOVE ALONG THE LANE" : "REDEPLOYING", ash);
        d.text(710, 407, 25, burst > 0 ? "BURST  " + to_string(int(burst) + 1) : "BURST READY", gold);
    }
};
} // namespace field
