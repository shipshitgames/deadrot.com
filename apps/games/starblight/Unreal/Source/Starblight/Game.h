#pragma once
#include "Field.h"
namespace field {
struct Starblight : Round {
    static constexpr auto category = "ORBITAL INTERCEPTION", action = "LAUNCH",
                          goal = "Dodge the beam and destroy the carrier.";
    static constexpr auto name = "STARBLIGHT",
                          hint = "Drag to fly. Auto-fire clears the swarm. Destroy the carrier.";
    static constexpr auto accent = gold;
    struct Ship {
        float x = 0, y = 0;
        int hp = 0;
    };
    Ship enemies[32];
    float x = 500, y = 240, clock = 0, spawn = 0, reload = 0, tx = 0, ty = 0;
    float warning = 0, beam = 0;
    int hull = 6, count = 0;
    void update(float dt, Touch t) {
        clock += dt;
        if (warning <= 0) {
            warning = 3;
            beam = x;
        }
        warning -= dt;
        if (warning <= 0 && std::abs(x - beam) < 60) {
            hull -= 2;
            if (hull <= 0) {
                finish(false);
                return;
            }
        }
        spawn -= dt;
        reload -= dt;
        if (t.held) {
            x += std::clamp(t.x - x, -400 * dt, 400 * dt);
            y += std::clamp(t.y - y, -400 * dt, 400 * dt);
        }
        x = std::clamp(x, 50.f, 950.f);
        y = std::clamp(y, 90.f, 430.f);
        if (spawn <= 0 && count < 31) {
            float a = count * 2.4f;
            enemies[count] = {500 + 520 * std::cos(a), 250 + 295 * std::sin(a), count == 30 ? 24 : 2};
            ++count;
            spawn = .85f - .012f * count;
        }
        float best = 1500;
        int index = -1;
        for (int i = 0; i < count; ++i) {
            auto &e = enemies[i];
            if (e.hp <= 0)
                continue;
            float r = std::hypot(x - e.x, y - e.y);
            if (r < (i == 30 ? 45 : 23)) {
                if (i == 30 || --hull == 0) {
                    finish(false);
                    return;
                }
                e.hp = 0;
                continue;
            }
            float k = dt * (i == 30 ? 48 : 85) / r;
            e.x += (x - e.x) * k;
            e.y += (y - e.y) * k;
            if (r < best) {
                best = r;
                index = i;
            }
        }
        if (reload <= 0 && index >= 0 && best < 350) {
            auto &e = enemies[index];
            tx = e.x;
            ty = e.y;
            reload = .27f - score * .00035f;
            if (--e.hp == 0) {
                score += 10;
                if (index == 30)
                    finish(true);
            }
        }
    }
    void paint(Screen &d) const {
        if (warning > 0) {
            d.box(beam - 60, 80, 120, 350, warning < .45f ? red : steel);
            d.text(beam - 49, 94, 18, "EVASIVE", gold);
        }
        for (int i = 0; i < 96; i++)
            d.box((i * 311) % 990, std::fmod(i * 113 + clock * 15, 500.f), 2, 2, ash);
        for (int i = 0; i < count; ++i)
            if (enemies[i].hp > 0) {
                auto e = enemies[i];
                int r = i == 30 ? 32 : 11;
                d.box(e.x - r, e.y - r, 2 * r, 2 * r, red);
                d.box(e.x - 6, e.y - 3, 12, 6, gold);
            }
        if (reload > .17f)
            d.line(x, y, tx, ty, 3, fire);
        for (int i : {-1, 1})
            d.line(x, y - 20, x + i * 17, y + 14, 6, bone);
        d.box(x - 4, y, 8, 24, gold);
        d.bar(62, 60, 220, hull / 6.f, mint);
        d.text(62, 438, 21, count == 31 ? "CARRIER INBOUND" : "CONTACTS  " + to_string(count) + " / 30",
               gold);
    }
};
} // namespace field
