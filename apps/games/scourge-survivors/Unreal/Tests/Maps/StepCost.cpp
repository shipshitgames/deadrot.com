#include "Breach.h"
#include <chrono>
#include <cstdio>

using namespace ashgate;
int main() {
    // Replay the same full pool in both revisions. Keep firing and routing,
    // disable kills, drafts and reinforcements, and move the target every step.
    Run initial;
    initial.phase = Phase::Running;
    initial.wave = 3;
    initial.nextSpawn = 1000;
    initial.hp = 10000;
    initial.power = 0;
    for (int i = 0; i < Run::capacity; ++i) {
        float lane = (i / 4 - 2.5f) * 2;
        Vec pos = i % 4 < 2 ? Vec{lane, i % 2 ? -10.f : 10.f} : Vec{i % 2 ? -10.f : 10.f, lane};
        initial.enemies[i] = {pos, i == 1 ? Host::Crown : i % 3 ? Host::Ripper : Host::Hound, 100};
    }
    constexpr int steps = 600, repeats = 20;
    std::array<double, 5> times{};
    int sum = 0;
    for (auto &cost : times) {
        auto start = std::chrono::steady_clock::now();
        for (int j = 0; j < repeats; ++j) {
            Run r = initial;
            for (int i = 0; i < steps; ++i) {
                r.yaw = .035f * i;
                r.move = {0, 1};
                r.advance(Run::step);
            }
            sum += r.shots + r.hp;
        }
        auto elapsed = std::chrono::steady_clock::now() - start;
        cost = std::chrono::duration<double, std::micro>(elapsed).count() / (steps * repeats);
    }
    std::sort(times.begin(), times.end());
    std::printf("24 Hosts, median %.3f us/step (%.3f..%.3f), checksum %d\n",
                times[2], times.front(), times.back(), sum);
}
