#pragma once
#include <algorithm>
#include <cmath>
#include <string>

namespace field {
constexpr unsigned ink = 0x100f16, steel = 0x343646, ash = 0x9295a5, bone = 0xffeed9, fire = 0xff652f,
                   red = 0xd32741, mint = 0x76ebbc, gold = 0xffc960;
struct Touch {
    float x = 0, y = 0;
    bool held = false, tap = false;
};
struct Screen {
    virtual ~Screen() = default;
    virtual void box(float x, float y, float w, float h, unsigned color) = 0;
    virtual void text(float x, float y, float height, const std::string &value, unsigned color = bone) = 0;
    virtual void line(float x, float y, float u, float v, float width, unsigned color) = 0;
    void bar(float x, float y, float w, float ratio, unsigned color) {
        box(x, y, w, 8, steel);
        box(x, y, w * std::clamp(ratio, 0.f, 1.f), 8, color);
    }
    void soldier(float x, float y, unsigned color, float size = 1) {
        box(x - 11 * size, y - 29 * size, 22 * size, 23 * size, color);
        box(x - 8 * size, y - 42 * size, 16 * size, 12 * size, bone);
        box(x - 3 * size, y - 39 * size, 12 * size, 4 * size, ink);
        for (int i : {-1, 1})
            box(x + (7 * i - 3) * size, y - 9 * size, 6 * size, 9 * size, ash);
    }
};
struct Round {
    int score = 0;
    bool over = false, won = false;
    void finish(bool success) {
        over = true;
        won = success;
    }
};
using std::to_string;
} // namespace field
