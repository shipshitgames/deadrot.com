#pragma once
#include "Breach.h"
#include <string>
#include <vector>
namespace ashgate {
// An image names its texture in text. Generated UI art lives in packages/assets.
enum class Element { Block, Label, Circle, Arc, Line, Image };
struct Item {
    Element kind;
    float x, y, w, h;
    unsigned color;
    float alpha;
    std::string text;
    float fill = 1;
};
struct FieldUI {
    std::vector<Item> items;
    // The logical canvas is 390 points high, with controls inset from both cutouts.
    bool desktop = false;
    bool settings = false; // The title shows either the fighters or the settings.
    float width = 844;
    float inset = 42;
    int stick = -1, look = -1, trigger = -1;
    Vec home{}, cursor{}, previous{};
    void layout(const Run &r, int best);
    void start(Run &r);
    void cycleSetting(Run &r, int row);
    void press(Run &r, int id, Vec p);
    void drag(Run &r, int id, Vec p);
    void release(Run &r, int id);
    void cancel(Run &r);

  private:
    struct Card {
        float x, w;
    };
    static constexpr float cardTop = 178;
    Card card(int index) const;
    void fighters(const Run &r);
    void image(float x, float y, float w, float h, std::string name);
    void rect(float x, float y, float w, float h, unsigned color, float a = 1);
    void label(float x, float y, float size, std::string s, unsigned c = 0xffeed9, float align = 0);
    void circle(Vec p, float radius, unsigned c, float stroke, float a = 1);
    void arc(Vec p, float radius, unsigned c, float stroke, float fill, float a = 1);
    void line(Vec a, Vec b, unsigned c, float opacity = 1);
};
} // namespace ashgate
