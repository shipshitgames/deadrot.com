#pragma once
#include "Field.h"
namespace field {
struct Rothulk : Round {
    static constexpr auto category = "BIO-SHIP INFILTRATION", action = "BOARD SHIP",
                          goal = "Cross nine decks and reach the core.";
    static constexpr auto name = "ROTHULK",
                          hint = "Hold left or right to move. Tap above the deck to leap forward.";
    static constexpr auto accent = red;
    float x = 90, y = 345, v = 0;
    bool grounded = true, dead[9] = {};
    static int deck(int i) { return 345 - i % 3 * 35; }
    void update(float dt, Touch t) {
        if (t.tap && t.y < 345 && grounded) {
            v = -650;
            grounded = false;
        }
        if (t.held || !grounded)
            x = std::max(40.f, x + dt * (t.held && t.y >= 345 && t.x < 500 ? -248 : 248));
        float last = y;
        v += 1500 * dt;
        y += v * dt;
        grounded = false;
        for (int i = 0; i < 9; i++) {
            float offset = x - i * 300;
            if (offset >= 0 && offset <= 236 && last <= deck(i) && y >= deck(i)) {
                y = deck(i);
                v = 0;
                grounded = true;
            }
            if (i > 0 && i < 8 && !dead[i] && std::abs(offset - 115) < 23 && y >= deck(i) - 24 &&
                y <= deck(i) + 10) {
                if (v > 0 && last <= deck(i) - 24) {
                    dead[i] = true;
                    v = -220;
                    score += 20;
                } else
                    finish(false);
            }
        }
        if (y > 500)
            finish(false);
        if (x >= 2540 && grounded) {
            score += 100;
            finish(true);
        }
    }
    void paint(Screen &d) const {
        float cam = std::max(0.f, x - 230);
        for (int i = 0; i < 9; i++) {
            float p = i * 300 - cam;
            int h = deck(i);
            d.box(p, h, 236, 415 - h, steel);
            d.box(p, h, 236, 6, red);
            if (i > 0 && i < 8 && !dead[i])
                d.box(p + 103, h - 24, 24, 24, mint);
            if (i == 8)
                d.box(p + 140, h - 68, 16, 68, gold);
        }
        d.soldier(x - cam, y, fire);
        d.bar(300, 65, 400, x / 2540, gold);
        d.text(65, 440, 23, "BACK", ash);
        d.text(795, 440, 23, "FORWARD", ash);
    }
};
} // namespace field
