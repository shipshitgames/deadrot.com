#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace ashgate {
struct Vec {
    float x = 0, y = 0;
    Vec operator+(Vec v) const { return {x + v.x, y + v.y}; }
    Vec operator-(Vec v) const { return {x - v.x, y - v.y}; }
    Vec operator*(float s) const { return {x * s, y * s}; }
    float length() const { return std::sqrt(x * x + y * y); }
    Vec unit() const { return *this * (1.f / std::max(.0001f, length())); }
    Vec right() const { return {y, -x}; }
    float dot(Vec v) const { return x * v.x + y * v.y; }
};
inline Vec heading(float a) {
    return {std::sin(a), std::cos(a)};
}
enum class Phase { Ready, Running, Paused, Draft, Lost, Cleared };
enum class Host { Ripper, Hound, Crown };
struct Enemy {
    Vec position;
    Host type = Host::Ripper;
    int health = 0;
    float hit = 0, attack = 0, gait = 0, movement = 0;
    bool alive() const { return health > 0; }
};
struct Preferences {
    bool automatic = true, reducedMotion = false;
    int sensitivity = 2, brightness = 1;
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
    static constexpr int capacity = 24;
    static constexpr float step = 1.f / 60.f;
    static constexpr float bounds = 11;
    Phase phase = Phase::Ready;
    std::array<Enemy, capacity> enemies{};
    Vec player{0, -4}, move{}, impact{};
    float yaw = 0, time = 0, damageFlash = 0, flash = 0, pulse = 0, recharge = 0;
    int hp = 100, kills = 0, level = 1, xp = 0, wave = 1, shots = 0;
    int power = 2;
    float interval = .31f;
    float nextSpawn = 0, cooldown = 0, remainder = 0;
    int spawned = 0;
    float stride = 0;
    void start();
    void pause();
    void choose(int index);
    void advance(float seconds);
    void nova();
    int required() const { return 2 + level * 2; }
    Vec facing() const { return heading(yaw); }
    int target() const;

  private:
    void spawn(Vec pos, Host type);
    void strike(Enemy &enemy, int amount);
    void tick();
};
} // namespace ashgate
