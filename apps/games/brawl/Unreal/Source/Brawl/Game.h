#pragma once
#include "Field.h"
namespace field {
struct Brawl : Round {
    static constexpr auto category = "ARENA DUEL", action = "FIGHT",
                          goal = "Defeat your rival in thirty seconds.";
    static constexpr auto name = "BRAWL",
                          hint = "Strike between attacks. Hold guard when the rival flashes gold.";
    static constexpr auto accent = red;
    int hp = 100, rival = 100, cycle = 0;
    float windup = 1.6f, cooldown = 0, time = 30;
    bool guard = false;
    void update(float dt, Touch t) {
        windup -= dt;
        cooldown -= dt;
        time -= dt;
        guard = t.held && t.x < 500 && cooldown <= .12f;
        if (t.tap && t.x >= 500 && cooldown <= 0) {
            cooldown = .48f;
            rival -= windup < .45f ? 4 : 9;
            score += 5;
        }
        if (rival <= 0) {
            finish(true);
            return;
        }
        if (windup <= 0) {
            hp -= guard ? 2 : 24;
            windup = 1.05f + (++cycle * 7 % 5) * .17f;
        }
        if (hp <= 0 || time <= 0)
            finish(hp > rival);
    }
    void paint(Screen &d) const {
        d.bar(65, 90, 340, hp * .01f, fire);
        d.bar(595, 90, 340, rival * .01f, mint);
        d.text(478, 76, 26, to_string(int(time)), gold);
        d.box(110, 340, 780, 14, steel);
        d.soldier(380, 340, fire, 4);
        d.soldier(620, 340, windup < .45f ? gold : mint, 4);
        d.box(415, 230, cooldown > .32f ? 173 : 46, 24, fire);
        d.box(windup > 1 && cycle > 0 ? 425 : 540, 265, windup > 1 && cycle > 0 ? 160 : 45, 24, mint);
        if (guard)
            d.box(453, 186, 14, 132, bone);
        d.text(150, 410, 26, "HOLD / GUARD", bone);
        d.text(671, 410, 26, "TAP / STRIKE", fire);
    }
};
} // namespace field
