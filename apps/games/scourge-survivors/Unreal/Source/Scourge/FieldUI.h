#pragma once
#include "Breach.h"
#include <string>
#include <vector>
namespace ashgate {
enum class Element { Block, Label, Circle, Line };
struct Item {
    Element kind;
    float x, y, w, h;
    unsigned color;
    float alpha;
    std::string text;
};
struct FieldUI {
    std::vector<Item> items;
    // The logical canvas is 390 points high, with controls inset from both cutouts.
    bool desktop = false;
    float width = 844;
    float inset = 42;
    int stick = -1, look = -1, trigger = -1;
    Vec home{}, cursor{}, previous{};
    void layout(const Run &r, int best);
    void cycleSetting(Run &r, int row);
    void press(Run &r, int id, Vec p);
    void drag(Run &r, int id, Vec p);
    void release(Run &r, int id);
    void cancel(Run &r);

  private:
    void rect(float x, float y, float w, float h, unsigned color, float a = 1);
    void label(float x, float y, float size, std::string s, unsigned c = 0xffeed9, float align = 0);
    void circle(Vec p, float radius, unsigned c, float stroke, float a = 1);
    void line(Vec a, Vec b, unsigned c, float opacity = 1);
};
} // namespace ashgate
