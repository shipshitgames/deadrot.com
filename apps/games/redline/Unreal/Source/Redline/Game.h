#pragma once
#include "Field.h"
namespace field {
struct Redline : Round {
    static constexpr auto category = "ENDLESS COURIER RUN", action = "START RUN",
                          goal = "Clear each gate as the road accelerates.";
    static constexpr auto name = "REDLINE",
                          hint = "Tap left to jump. Hold right to roll under hanging gates.";
    static constexpr auto accent = fire;
    float height = 0, speed = 0, road = 0, gate = 930;
    int passed = 0;
    bool rolling = false;
    bool high() const { return ((passed * 7 + passed / 3) % 5) < 2; }
    void update(float dt, Touch t) {
        rolling = t.held && t.x >= 500 && height == 0;
        if (t.tap && t.x < 500 && height == 0)
            speed = 620;
        speed -= 1650 * dt;
        height = std::max(0.f, height + speed * dt);
        float travel = dt * std::min(570.f, 310.f + passed * 9);
        road += travel;
        gate -= travel;
        score = int(road / 10);
        if (gate < 175 && gate > 103 && (high() ? (!rolling || height > 0) : height < 45))
            finish(false);
        if (gate < -50) {
            ++passed;
            gate = 585 + (passed * 137) % 330;
        }
    }
    void paint(Screen &d) const {
        for (int i = 0; i < 16; ++i) {
            float x = i * 76 - std::fmod(road * .22f, 76.f), h = 65 + i * 47 % 160;
            d.box(x, 365 - h, 65, h, steel);
            d.box(x + 8, 371 - h, 4, 14, fire);
        }
        d.box(0, 365, 1000, 60, ink);
        d.box(0, 365, 1000, 5, fire);
        for (int i = 0; i < 14; i++)
            d.line(i * 84 - std::fmod(road, 84.f), 372, i * 84 - std::fmod(road, 84.f) - 22, 407, 4, steel);
        if (high()) {
            d.box(gate, 57, 38, 274, red);
            d.box(gate - 5, 320, 48, 11, gold);
        } else {
            d.box(gate, 320, 38, 45, red);
            d.box(gate, 320, 38, 6, gold);
        }
        d.line(51, 352 - height, 143, 352 - height, 6, fire);
        if (rolling)
            d.box(130, 343, 44, 22, gold);
        else
            d.soldier(150, 365 - height, fire, 1.35);
        d.text(65, 440, 23, "JUMP", bone);
        d.text(443, 440, 23, to_string(passed) + " GATES", gold);
        d.text(809, 440, 23, "HOLD / ROLL", bone);
    }
};
} // namespace field
