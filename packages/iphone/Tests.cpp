#include "redline/Unreal/Source/Redline/Game.h"
#include "deadlane/Unreal/Source/Deadlane/Game.h"
#include "rothulk/Unreal/Source/Rothulk/Game.h"
#include "starblight/Unreal/Source/Starblight/Game.h"
#include "brawl/Unreal/Source/Brawl/Game.h"
#include "pactfall/Unreal/Source/Pactfall/Game.h"
#include "warline/Unreal/Source/Warline/Game.h"
#include <cassert>
#include <cstdio>
using namespace field;
constexpr float tick = 1.f / 60;
Touch tap(float x, float y) { return {x, y, true, true}; }
int main() {
    Redline runner;
    for (int i = 0; i < 600 && !runner.over; i++)
        runner.update(tick, {});
    assert(runner.over && !runner.won);
    runner = {};
    for (int i = 0; i < 6000 && !runner.over; i++) {
        float lead = (runner.gate - 175) / std::min(570.f, 310.f + 9 * runner.passed);
        runner.update(tick, runner.high()                                   ? Touch{800, 410, true, false}
                            : lead < .22f && lead > 0 && runner.height == 0 ? tap(200, 410)
                                                                            : Touch{});
    }
    assert(!runner.over && runner.passed > 50);
    Deadlane lane;
    for (int i = 0; i < 6000 && !lane.over; i++)
        lane.update(tick, {});
    assert(lane.over && !lane.won);
    lane = {};
    for (int i = 0; i < 9000 && !lane.over; i++) {
        int slot = (i / 30) % 8;
        lane.update(tick, i % 30 == 0 ? tap(150 + slot * 100, slot % 2 ? 317 : 183) : Touch{});
    }
    assert(lane.won && lane.wave == 5);
    Warline map;
    for (int i = 0; i < 15; i++)
        map.update(tick, tap(800, 420));
    assert(map.over && !map.won);
    map = {};
    for (int i = 0; i < 15 && !map.over; i++) {
        if (i < 6) {
            map.update(tick, tap(120, 140));
            map.update(tick, tap(120, 410));
        } else
            for (int k = 1; k < 6; k++) {
                map.update(tick, tap(150 + 290 * (k % 3), 165 + 120 * (k / 3)));
                while (map.scrap >= 2 && map.army[k] < map.threat[k])
                    map.update(tick, tap(420, 420));
            }
        map.update(tick, tap(800, 420));
    }
    assert(map.won);
    Brawl duel;
    for (int i = 0; i < 1800 && !duel.over; i++)
        duel.update(tick, duel.windup < .48f ? Touch{100, 400, true, false}
                          : i % 32 == 0      ? tap(800, 400)
                                             : Touch{});
    assert(duel.won);
    Pactfall siege;
    for (int i = 0; i < 14400 && !siege.over; i++)
        siege.update(tick, siege.burst <= 0 && siege.units[0].x > 530 && i % 30 == 0
                               ? tap(850, 425)
                               : Touch{920, 250, true, false});
    assert(siege.won);
    Starblight flight;
    for (int i = 0; i < 5400 && !flight.over; i++)
        flight.update(tick, {});
    assert(flight.over && !flight.won);
    flight = {};
    for (int i = 0; i < 5400 && !flight.over; i++)
        flight.update(tick, Touch{(i / 180) % 2 ? 390.f : 610.f, 250, true, false});
    assert(flight.won);
    Rothulk hulk;
    for (int i = 0; i < 1800 && !hulk.over; i++) {
        float local = std::fmod(hulk.x, 300.f);
        hulk.update(tick, hulk.grounded && local >= (int(hulk.x / 300) % 3 == 2 ? 191 : 226)
                              ? tap(700, 100)
                              : Touch{800, 405, true, false});
    }
    assert(hulk.won);
    puts("All seven field simulations passed");
}
