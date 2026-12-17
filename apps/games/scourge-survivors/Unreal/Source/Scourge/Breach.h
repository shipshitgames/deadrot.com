#pragma once
#include "Maps/Arena.h"

namespace ashgate {
enum class Phase { Ready, Running, Paused, Draft, Lost, Cleared };
enum class Host { Ripper, Hound, Crown };
// An announced flank: always through the west gate, and through the east gate
// as well once the gallery has already been rushed.
struct Rush {
    float remaining = 0;
    bool pincer = false;
};
struct Enemy {
    Vec position;
    Host type = Host::Ripper;
    int health = 0;
    float hit = 0, attack = 0, gait = 0, movement = 0;
    float feet = 0;
    Vec waypoint{};
    int rethink = 0, via = -1;
    bool rush = false;
    bool alive() const { return health > 0; }
};
// The four playable Pyre. Names and roles follow the character lore, and Ranger
// is the baseline that the encounter is tuned against.
struct Fighter {
    const char *name, *role, *trait;
    int health;
    float speed;
    float armor = 0;
    float mend = 0;   // Health restored each second.
    int critical = 0; // Every nth shot deals double damage.
};
inline constexpr std::array<Fighter, 4> roster{{
    {"RANGER", "Balanced trooper", "100 HP   /   Fast & steady", 100, 7.6f},
    {"BULWARK", "Breach anchor", "145 HP   /   12% armor   /   Heavy", 145, 6.8f, .12f},
    {"VECTOR", "Fast skirmisher", "85 HP   /   Blazing speed   /   6th x2", 85, 9.0f, 0, 0, 6},
    {"PATCH", "Field support", "110 HP   /   Heals 1 HP every 2 s", 110, 7.6f, 0, .5f},
}};
struct Preferences {
    bool automatic = true, reducedMotion = false;
    int sensitivity = 2, brightness = 1, fighter = 0;
    float lookScale() const { return .5f + .25f * sensitivity; }
    bool operator==(const Preferences &) const = default;
};
struct Run {
    Preferences options;
    bool firing = false;
    float pitch = 0;
    float lastCast = -10, attuned = -10;
    std::array<int, 3> augments{};
    int lastAugment = 0;
    void look(float dx, float dy) {
        yaw += dx * options.lookScale();
        pitch = std::clamp(pitch + dy * options.lookScale(), -.97f, 1.12f);
    }
    static constexpr int bossHealth = 105;
    static constexpr int rushHealth = 12; // Survives one Nova and punishes gallery camping.
    static constexpr int capacity = 24;
    static constexpr float step = 1.f / 60.f;
    static constexpr float bounds = maps::foundryMap.bounds;
    static constexpr float novaCooldown = 6.f;
    static constexpr float dashMaxCooldown = 1.6f;
    Phase phase = Phase::Ready;
    std::array<Enemy, capacity> enemies{};
    Vec player = maps::foundryMap.start, move{}, impact{}, dashDir{};
    float feet = 0, fallSpeed = 0, impactHeight = 0;
    Rush warning{};
    float nextRush = 6, perch = 0;
    int rushes = 0;
    float yaw = 0, time = 0, damageFlash = 0, flash = 0, pulse = 0, recharge = 0;
    float dashTimer = 0, dashCooldown = 0;
    float hitMarker = 0, shake = 0, recoil = 0, streakTimer = 0;
    bool hitKill = false;
    int streak = 0;
    // One-shot audio triggers consumed by the Unreal host each frame.
    bool sfxShot = false, sfxHit = false, sfxKill = false, sfxNova = false, sfxDash = false, sfxHurt = false,
         sfxUpgrade = false;
    int hp = 100, kills = 0, level = 1, xp = 0, wave = 1, shots = 0;
    int power = 2;
    float interval = .20f;
    float mending = 0;
    float nextSpawn = 0, cooldown = 0;
    double remainder = 0;
    int spawned = 0;
    float stride = 0;
    void start();
    void pause();
    void choose(int index);
    void advance(float seconds);
    void nova();
    void dash();
    void clearAudio() {
        sfxShot = sfxHit = sfxKill = sfxNova = sfxDash = sfxHurt = sfxUpgrade = false;
    }
    const Fighter &fighter() const { return roster[options.fighter]; }
    int required() const { return 2 + level * 2; }
    Vec facing() const { return heading(yaw); }
    int target() const;

  private:
    Enemy *spawn(maps::GateId gate, Host type, int slot = 0, int via = -1);
    void rush();
    void waves();
    void pursue(Enemy &enemy);
    void travel();
    void strike(Enemy &enemy, int amount);
    void tick();
};
} // namespace ashgate
