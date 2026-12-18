#pragma once
#include "Field.h"
namespace field {
struct Warline : Round {
    static constexpr auto category = "DISTRICT CAMPAIGN", action = "BEGIN CAMPAIGN",
                          goal = "Secure six districts in fifteen turns.";
    static constexpr auto name = "WARLINE",
                          hint = "Select a district. Build mills or raise troops. Secure all six.";
    static constexpr auto accent = mint;
    int mills[6] = {1}, army[6] = {3}, threat[6] = {0, 2, 4, 7, 9, 13};
    int turn = 1, scrap = 6, selected = 0;
    void update(float, Touch t) {
        if (!t.tap)
            return;
        if (t.y >= 105 && t.y < 345 && t.x >= 65 && t.x < 935) {
            selected = int((t.x - 65) / 290) + 3 * int((t.y - 105) / 120);
            return;
        }
        if (t.y < 380)
            return;
        int i = selected;
        if (t.x < 340) {
            if (scrap >= 4 && threat[i] == 0) {
                scrap -= 4;
                mills[i]++;
            }
            return;
        }
        if (t.x < 650) {
            if (scrap >= 2) {
                scrap -= 2;
                army[i] += 2;
            }
            return;
        }
        score = 0;
        for (int k = 0; k < 6; k++) {
            int losses = std::min(army[k], threat[k]);
            army[k] -= losses;
            threat[k] -= losses;
            if (threat[k] == 0) {
                scrap += mills[k];
                score += 100;
            } else if (turn % 3 == 0)
                threat[k]++;
        }
        if (score == 600)
            finish(true);
        else if (++turn > 15)
            finish(false);
    }
    void paint(Screen &d) const {
        d.text(65, 60, 22, "TURN " + to_string(turn) + " / 15      SCRAP " + to_string(scrap), gold);
        for (int i = 0; i < 6; i++) {
            int x = 65 + i % 3 * 290, y = 105 + i / 3 * 120;
            d.box(x, y, 278, 108, steel);
            d.box(x, y, 6, 108, threat[i] ? red : mint);
            if (selected == i)
                d.box(x, y, 278, 5, gold);
            d.text(x + 18, y + 15, 21, "DISTRICT " + to_string(i + 1) + "    MILLS " + to_string(mills[i]),
                   bone);
            d.text(x + 18, y + 58, 20, "PACT " + to_string(army[i]) + "    ROT " + to_string(threat[i]),
                   threat[i] ? gold : mint);
        }
        d.text(70, 410, 22, "MILL   -4", mint);
        d.text(360, 410, 22, "TROOPS   -2", bone);
        d.text(710, 410, 22, "END TURN", gold);
    }
};
} // namespace field
