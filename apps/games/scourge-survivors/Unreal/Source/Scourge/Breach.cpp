#include "Breach.h"
#include "Maps/Routes.h"

namespace ashgate {
namespace {
constexpr auto &arena = maps::foundryMap;
float body(const Enemy &e) {
    return e.feet + (e.type == Host::Crown ? 2.1f : e.type == Host::Hound ? .82f : 1.35f);
}
bool exposed(const Run &r, const Enemy &e) {
    return maps::clearLine({r.player, r.feet + 1.53f}, {e.position, body(e)});
}
bool inReach(const Run &r, const Enemy &e) {
    if (std::abs(e.feet - r.feet) > 1)
        return false;
    float reach = 1.12f;
    if (e.type == Host::Crown) {
        reach = 1.85f;
        // Reach into the low passage only by the amount needed to keep
        // the Crown outside. Its chest still needs a clear line to Pyre.
        if (r.feet == 0 && e.feet == 0)
            reach = std::max(reach, (maps::crownGoal(r.player) - r.player).length() + .12f);
    }
    return (r.player - e.position).length() <= reach && exposed(r, e);
}
} // namespace
Enemy *Run::spawn(maps::GateId gate, Host type, int slot, int via) {
    Vec pos = arena.gates[gate].spawn(slot);
    // A planned arrival keeps its gate. Its warning covers the 3.3 m that
    // remain at the closest ramp post, which must not cancel the rush.
    if (via < 0 && (pos - player).length() < 4)
        pos = arena.gates[(gate + 2) % 4].spawn(slot);
    for (auto &e : enemies)
        if (!e.alive()) {
            e = {pos, type, type == Host::Crown ? bossHealth : type == Host::Hound ? 3 : 6,
                 0,   0,    float(spawned++)};
            e.via = via;
            return &e;
        }
    return nullptr;
}
void Run::start() {
    auto saved = options;
    *this = Run{};
    options = saved;
    hp = fighter().health;
    phase = Phase::Running;
    spawn(maps::North, Host::Ripper);
    spawn(maps::East, Host::Hound);
    spawn(maps::South, Host::Ripper, -1, 1);
    spawn(maps::South, Host::Ripper, 1, 1);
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
    sfxUpgrade = true;
    if (index == 0)
        power += 2;
    if (index == 1)
        interval *= .72f;
    if (index == 2) {
        hp = std::min(fighter().health, hp + 40);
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
        float rise = feet - e.feet;
        float aim = rise + 1.53f + z * std::tan(pitch - .05515f);
        float top = e.type == Host::Crown ? 3.95f : e.type == Host::Hound ? 1.18f : 2.48f;
        // Automatic casting also spans the two levels without a pitch change.
        float margin = (options.automatic ? .35f + std::abs(rise) : .07f) + .035f * z;
        if (aim < -margin || aim > top + margin)
            continue;
        float score = d.length() + side * 3;
        if (score < closest && exposed(*this, e)) {
            closest = score;
            selected = i;
        }
    }
    return selected;
}
void Run::strike(Enemy &e, int amount) {
    e.health -= amount;
    e.hit = .14f;
    sfxHit = true;
    if (e.alive()) {
        hitMarker = std::max(hitMarker, .14f);
        hitKill = false;
        return;
    }
    ++kills;
    ++streak;
    streakTimer = 3.5f;
    hitMarker = .24f;
    hitKill = true;
    shake = std::max(shake, .22f);
    sfxKill = true;
    // Push-forward sustain: close-range kills siphon +2 HP (not on gallery rush hounds).
    if (!e.rush && hp < fighter().health && (e.position - player).length() < 4.5f)
        hp = std::min(fighter().health, hp + 2);
    if (e.type == Host::Crown) {
        phase = Phase::Cleared;
        move = {};
        return;
    }
    // A held gallery must not pay for the upgrades that keep it safe.
    xp += !e.rush;
}
void Run::nova() {
    if (phase != Phase::Running || recharge > 0)
        return;
    recharge = novaCooldown;
    pulse = .45f;
    shake = std::max(shake, .45f);
    recoil = std::max(recoil, .04f);
    sfxNova = true;
    for (auto &e : enemies)
        if (e.alive()) {
            Vec d = e.position - player;
            float dz = e.feet - feet;
            if (d.dot(d) + dz * dz < 5.5f * 5.5f && exposed(*this, e))
                strike(e, 8);
        }
}
void Run::dash() {
    if (phase != Phase::Running || dashCooldown > 0)
        return;
    Vec wish = (facing() * move.y + facing().right() * move.x);
    dashDir = wish.length() > .05f ? wish.unit() : facing();
    dashTimer = .15f;
    dashCooldown = dashMaxCooldown;
    shake = std::max(shake, .18f);
    sfxDash = true;
}
void Run::advance(float seconds) {
    if (phase != Phase::Running)
        return;
    // A stall or an app resume must not play out as unseen combat.
    if (!(seconds > 0))
        return;
    // Accumulate fractional ticks. Keep the unconsumed portion across a draft
    // and tolerate float round-off when a frame ends on a tick boundary.
    remainder += double(std::min(seconds, .2f)) * 60;
    while (remainder >= 1 - .000001 && phase == Phase::Running) {
        remainder -= 1;
        if (std::abs(remainder) < .000001)
            remainder = 0;
        tick();
    }
}
void Run::travel() {
    if (dashTimer > 0) {
        maps::walk(player, feet, dashDir * (step * fighter().speed * 2.5f), false, &fallSpeed);
        stride += step * 18;
        return;
    }
    Vec wish = (facing() * move.y + facing().right() * move.x) * (1.f / std::max(1.f, move.length()));
    maps::walk(player, feet, wish * (step * fighter().speed), false, &fallSpeed);
    stride += wish.length() * step * 13;
}
void Run::waves() {
    if (wave == 1 && time >= 15)
        wave = 2;
    if (wave == 2 && time >= 30) {
        wave = 3;
        enemies.back().health = 0;
        spawn(player.y > 0 ? maps::South : maps::North, Host::Crown);
    }
    if (time >= nextSpawn) {
        constexpr maps::GateId order[] = {maps::West, maps::North, maps::East, maps::South};
        spawn(order[spawned % 4], spawned % 3 == 1 ? Host::Hound : Host::Ripper);
        nextSpawn = time + (wave == 1 ? 1.55f : wave == 2 ? 1.0f : 1.9f);
    }
    rush();
}
void Run::rush() {
    // The high ground sees the whole lane, so the Swarm answers a held gallery
    // from its ends. Every rush is announced, grows with the time spent up
    // there and leaves the drop open. Time spent below drains the pressure.
    // A ramp is as strong a post as the gallery, so it draws the rush too.
    bool holding = feet > 0 && !fallSpeed;
    perch = holding ? perch + step : std::max(0.f, perch - 2 * step);
    if (warning.remaining > 0) {
        warning.remaining = std::max(0.f, warning.remaining - step);
        if (warning.remaining > 0 || !holding)
            return;
        int size = std::min(6, 2 + int(perch / 5));
        for (int i = 0; i < size * (warning.pincer ? 2 : 1); ++i) {
            int side = i / size, slot = i % size;
            auto *e = spawn(side ? maps::East : maps::West, Host::Hound,
                            slot % 2 ? slot / 2 + 1 : -(slot / 2 + 1), side);
            if (e) {
                e->rush = true;
                e->health = rushHealth;
            }
        }
        ++rushes;
    } else if (holding && time >= nextRush) {
        // Keep a pack in the lane below while the flank arrives. It commits to
        // the short east climb and the first rush to the longer west approach.
        bool pack = std::any_of(enemies.begin(), enemies.end(), [](const Enemy &e) {
            return e.alive() && !e.rush && e.via == 1 && e.feet == 0;
        });
        for (int slot : {-1, 1})
            if (!pack)
                spawn(maps::South, Host::Ripper, slot, 1);
        warning = {1.25f, rushes > 0};
        nextRush = time + 5;
    }
}
void Run::pursue(Enemy &e) {
    e.hit = std::max(0.f, e.hit - step);
    e.attack = std::max(0.f, e.attack - step);
    bool boss = e.type == Host::Crown;
    float speed = boss ? 2.4f : e.rush ? 5.2f : e.type == Host::Hound ? 3.9f : 1.85f;
    Vec separation{};
    for (auto &other : enemies)
        if (other.alive() && &other != &e && std::abs(e.feet - other.feet) < 1) {
            Vec diff = e.position - other.position;
            float space = (boss || other.type == Host::Crown) ? 1.8f : 1.08f;
            if (diff.dot(diff) < space * space)
                separation = separation + diff.unit() * (space - diff.length());
        }
    // A dense pack may spread out but cannot cancel forward progress.
    Vec velocity = separation * std::min(3.f, .55f * speed / std::max(.001f, separation.length()));
    int floor = maps::surface(e.position, e.feet);
    if (!inReach(*this, e)) {
        if (--e.rethink <= 0 || (e.position - e.waypoint).length() < .045f) {
            int destination = fallSpeed ? maps::ground : maps::surface(player, feet);
            bool lane = e.via == 1 && !e.rush && destination == maps::gallery && floor == maps::ground &&
                        e.position.y < arena.lane.y - .2f;
            e.waypoint = lane ? maps::waypoint(e.position, floor, arena.lane, maps::ground, false)
                              : maps::waypoint(e.position, floor, player, destination, boss, e.via);
            e.rethink = 8;
        }
        Vec d = e.waypoint - e.position;
        velocity = velocity + d.unit() * std::min(speed, d.length() / step);
    } else if (e.attack <= 0 && damageFlash <= 0 && dashTimer <= 0) {
        hp = std::max(0, hp - int(std::lround((boss ? 21 : 9) * (1 - fighter().armor))));
        e.attack = 1.15f;
        damageFlash = .38f;
        shake = std::max(shake, .5f);
        sfxHurt = true;
        if (!hp) {
            phase = Phase::Lost;
            move = {};
            return;
        }
    }
    Vec previous = e.position;
    maps::walk(e.position, e.feet, velocity * step, boss);
    float travel = (e.position - previous).length();
    float size = boss ? 3.85f : e.type == Host::Hound ? 1.57f : 2.45f;
    // Each planted foot travels 26 model centimetres in half a cycle.
    e.gait += travel * 3.14159265f / (.26f * size);
    e.movement += (std::min(1.f, travel / (speed * step)) - e.movement) * .23f;
    if (maps::surface(e.position, e.feet) != floor) {
        e.rethink = 0;
        if (e.feet == arena.deck())
            e.via = -1;
    }
}
void Run::tick() {
    time += step;
    for (float *timer :
         {&damageFlash, &flash, &pulse, &recharge, &cooldown, &dashTimer, &dashCooldown, &hitMarker, &shake})
        *timer = std::max(0.f, *timer - step);
    recoil *= .78f;
    if (streakTimer > 0) {
        streakTimer = std::max(0.f, streakTimer - step);
        if (streakTimer <= 0)
            streak = 0;
    }
    if (hp < fighter().health && (mending += fighter().mend * step) >= 1) {
        mending -= 1;
        ++hp;
    }
    travel();
    waves();
    int lock = target();
    if ((options.automatic ? lock >= 0 : firing) && cooldown <= 0) {
        // A manual cast can miss. It still animates and consumes the cooldown.
        if (lock >= 0) {
            auto &e = enemies[lock];
            impact = e.position;
            impactHeight = body(e);
            bool critical = fighter().critical && (shots + 1) % fighter().critical == 0;
            strike(e, critical ? 2 * power : power);
        }
        lastCast = time;
        ++shots;
        flash = lock >= 0 ? .10f : 0.f;
        recoil = std::min(.055f, recoil + .022f);
        shake = std::max(shake, .10f);
        sfxShot = true;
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
            pursue(e);
            if (phase == Phase::Lost)
                return;
        }
}
} // namespace ashgate
