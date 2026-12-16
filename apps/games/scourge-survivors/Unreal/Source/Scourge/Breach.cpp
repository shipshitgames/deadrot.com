#include "Breach.h"
namespace ashgate {
void Run::spawn(Vec pos, Host type) {
    for (auto &e : enemies)
        if (!e.alive()) {
            e = {pos, type, type == Host::Crown ? bossHealth : type == Host::Hound ? 3 : 6,
                 0,   0,    float(spawned++)};
            return;
        }
}
void Run::start() {
    auto saved = options;
    *this = Run{};
    options = saved;
    phase = Phase::Running;
    spawn({-2.6f, 1.4f}, Host::Ripper);
    spawn({3.4f, 3.8f}, Host::Hound);
    spawn({.65f, 6}, Host::Ripper);
    spawn({-5, 7.8f}, Host::Ripper);
    nextSpawn = 2;
}
void Run::pause() {
    if (phase == Phase::Running)
        phase = Phase::Paused;
    move = {};
    firing = false;
}
void Run::choose(int index) {
    if (phase != Phase::Draft || index < 0 || index > 2)
        return;
    ++augments[index];
    lastAugment = index;
    attuned = time;
    if (index == 0)
        power += 2;
    if (index == 1)
        interval *= .70f;
    if (index == 2) {
        hp = std::min(100, hp + 40);
        recharge = 0;
    }
    phase = Phase::Running;
}
int Run::target() const {
    int selected = -1;
    float closest = 100;
    for (int i = 0; i < capacity; ++i) {
        const auto &e = enemies[i];
        if (!e.alive())
            continue;
        Vec d = e.position - player;
        float z = d.dot(facing()), side = std::abs(d.dot(facing().right()));
        if (z < 0 || side > (e.type == Host::Crown ? 1.15f : .5f) + z * .16f)
            continue;
        // A little vertical assistance keeps small, close targets playable on touch.
        float aim = 1.53f + z * std::tan(pitch - .05515f);
        float top = e.type == Host::Crown ? 3.95f : e.type == Host::Hound ? 1.18f : 2.48f;
        float margin = (options.automatic ? .35f : .07f) + .035f * z;
        if (aim < -margin || aim > top + margin)
            continue;
        float score = d.length() + side * 3;
        if (score < closest) {
            closest = score;
            selected = i;
        }
    }
    return selected;
}
void Run::strike(Enemy &e, int amount) {
    e.health -= amount;
    e.hit = .12f;
    if (e.alive())
        return;
    ++kills;
    if (e.type == Host::Crown) {
        phase = Phase::Cleared;
        move = {};
        return;
    }
    ++xp;
}
void Run::nova() {
    if (phase != Phase::Running || recharge > 0)
        return;
    recharge = 6;
    pulse = .45f;
    for (auto &e : enemies)
        if (e.alive() && (e.position - player).length() < 5.5f)
            strike(e, 8);
}
void Run::advance(float seconds) {
    if (phase != Phase::Running)
        return;
    remainder += std::clamp(seconds, 0.f, .2f);
    while (remainder >= step && phase == Phase::Running) {
        remainder -= step;
        tick();
    }
}
void Run::tick() {
    time += step;
    for (float *timer : {&damageFlash, &flash, &pulse, &recharge, &cooldown})
        *timer = std::max(0.f, *timer - step);
    Vec wish = (facing() * move.y + facing().right() * move.x) * (1.f / std::max(1.f, move.length()));
    player = player + wish * (step * 4.4f);
    stride += wish.length() * step * 10;
    player.x = std::clamp(player.x, -bounds, bounds);
    player.y = std::clamp(player.y, -bounds, bounds);
    if (wave == 1 && time >= 15)
        wave = 2;
    if (wave == 2 && time >= 30) {
        wave = 3;
        // Reserve a slot even if the player has avoided every host.
        enemies.back().health = 0;
        spawn({0, player.y > 0 ? -10.f : 10.f}, Host::Crown);
    }
    if (time >= nextSpawn) {
        Vec gate = heading(spawned * 2.399963f);
        gate = gate * (11.f / std::max(std::abs(gate.x), std::abs(gate.y)));
        if ((gate - player).length() < 4)
            gate = gate * (-1);
        spawn(gate, spawned % 3 == 1 ? Host::Hound : Host::Ripper);
        nextSpawn = time + (wave == 1 ? 1.95f : wave == 2 ? 1.22f : 2.4f);
    }
    int lock = target();
    if ((options.automatic ? lock >= 0 : firing) && cooldown <= 0) {
        // A manual cast can miss. It still animates and consumes the cooldown.
        if (lock >= 0) {
            auto &e = enemies[lock];
            impact = e.position;
            strike(e, power);
        }
        lastCast = time;
        ++shots;
        flash = lock >= 0 ? .09f : 0.f;
        cooldown = interval;
        if (phase == Phase::Cleared)
            return;
    }
    if (xp >= required()) {
        xp -= required();
        ++level;
        phase = Phase::Draft;
        move = {};
        return;
    }
    for (auto &e : enemies)
        if (e.alive()) {
            e.hit = std::max(0.f, e.hit - step);
            e.attack = std::max(0.f, e.attack - step);
            Vec d = player - e.position;
            bool boss = e.type == Host::Crown;
            float speed = boss ? 1.4f : e.type == Host::Hound ? 2.45f : 1.04f;
            Vec separation{};
            for (auto &other : enemies)
                if (other.alive() && &other != &e) {
                    Vec diff = e.position - other.position;
                    float space = (boss || other.type == Host::Crown) ? 1.8f : 1.08f;
                    if (diff.length() < space)
                        separation = separation + diff.unit() * (space - diff.length());
                }
            Vec previous = e.position;
            if (d.length() > (boss ? 1.85f : 1.12f)) {
                e.position = e.position + d.unit() * (step * speed);
            } else if (e.attack <= 0 && damageFlash <= 0) {
                hp = std::max(0, hp - (boss ? 21 : 9));
                e.attack = 1.15f;
                damageFlash = .38f;
                if (!hp) {
                    phase = Phase::Lost;
                    move = {};
                    return;
                }
            }
            e.position = e.position + separation * (step * 3);
            e.position.x = std::clamp(e.position.x, -11.6f, 11.6f);
            e.position.y = std::clamp(e.position.y, -11.6f, 11.6f);
            float travel = (e.position - previous).length();
            float size = boss ? 3.85f : e.type == Host::Hound ? 1.57f : 2.45f;
            // Each planted foot travels 26 model centimetres in half a cycle.
            e.gait += travel * 3.14159265f / (.26f * size);
            e.movement += (std::min(1.f, travel / (speed * step)) - e.movement) * .23f;
        }
}
} // namespace ashgate
