#pragma once
#include "Field.h"
namespace field {
struct Deadlane : Round {
    static constexpr auto category = "TOWER DEFENSE", action = "BUILD DEFENSES",
                          goal = "Hold the gate through five waves.";
    static constexpr auto name = "DEADLANE",
                          hint = "Tap a pad to build or upgrade. Defend the gate for five waves.";
    static constexpr auto accent = mint;
    struct Creep {
        float x = 0;
        int hp = 0;
    };
    struct Tower {
        int level = 0;
        float reload = 0, target = 0;
    };
    Tower towers[8];
    Creep swarm[10];
    int credits = 90, base = 5, wave = 1, sent = 0;
    float timer = 4;
    void update(float dt, Touch t) {
        if (t.tap && t.x >= 100 && t.x < 900 && std::abs(t.y - 250) < 92) {
            auto &tower = towers[int((t.x - 100) / 100)];
            if (tower.level < 3 && credits >= 30) {
                credits -= 30;
                tower.level++;
            }
        }
        timer -= dt;
        if (timer <= 0 && sent < 10) {
            swarm[sent++] = {40.f, 2 + wave};
            timer = 1.2f - wave * .09f;
        }
        for (int i = 0; i < 8; i++) {
            auto &tower = towers[i];
            tower.reload -= dt;
            if (!tower.level || tower.reload > 0)
                continue;
            for (auto &c : swarm)
                if (c.hp > 0 && std::abs(c.x - (150 + i * 100)) <= 125) {
                    tower.target = c.x;
                    tower.reload = .62f;
                    if ((c.hp -= tower.level) <= 0) {
                        score += 10;
                        credits += 8;
                    }
                    break;
                }
        }
        bool alive = false;
        for (auto &c : swarm)
            if (c.hp > 0) {
                c.x += (54 + 9 * wave) * dt;
                if (c.x >= 920) {
                    c.hp = 0;
                    if (--base <= 0) {
                        finish(false);
                        return;
                    }
                } else
                    alive = true;
            }
        if (sent == 10 && !alive) {
            if (wave == 5)
                finish(true);
            else {
                ++wave;
                sent = 0;
                timer = 3;
                credits += 30;
            }
        }
    }
    void paint(Screen &d) const {
        d.text(65, 78, 24, "WAVE " + to_string(wave) + " / 5", bone);
        d.text(425, 78, 24, to_string(credits) + " SCRAP", gold);
        d.text(805, 78, 24, "BASE " + to_string(base), mint);
        d.box(40, 215, 905, 70, steel);
        d.box(920, 185, 20, 130, mint);
        for (int i = 0; i < 8; i++) {
            const auto &a = towers[i];
            int x = 150 + i * 100, y = i % 2 ? 317 : 183;
            d.box(x - 32, y - 28, 64, 56, a.level ? mint : steel);
            d.text(x - 8, y - 15, 28, a.level ? to_string(a.level) : "+", a.level ? ink : bone);
            if (a.reload > .48f)
                d.line(x, y, a.target, 250, 4, gold);
        }
        for (auto c : swarm)
            if (c.hp > 0) {
                d.soldier(c.x, 270, red);
                d.bar(c.x - 16, 218, 32, float(c.hp) / (wave + 2), fire);
            }
        d.text(240, 420, 22, "BUILD / UPGRADE   30 SCRAP        MAX LEVEL   3", ash);
    }
};
} // namespace field
