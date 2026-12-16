#include "FieldUI.h"
namespace ashgate {
namespace {
constexpr unsigned orange = 0xff7028, white = 0xffefda, black = 0x100e13, red = 0xe83e28;
constexpr int middle = 1;
std::string number(int n) {
    return std::to_string(n);
}
} // namespace
void FieldUI::rect(float x, float y, float w, float h, unsigned color, float a) {
    items.push_back({Element::Block, x, y, w, h, color, a, {}});
}
void FieldUI::label(float x, float y, float size, std::string s, unsigned c, float align) {
    items.push_back({Element::Label, x, y, size, align, c, 1, std::move(s)});
}
void FieldUI::circle(Vec p, float radius, unsigned c, float stroke, float a) {
    items.push_back({Element::Circle, p.x, p.y, radius, stroke, c, a, {}});
}
void FieldUI::line(Vec a, Vec b, unsigned c, float opacity) {
    items.push_back({Element::Line, a.x, a.y, b.x, b.y, c, opacity, {}});
}
void FieldUI::layout(const Run &r, int best) {
    items.clear();
    float l = inset + 12, b = width - l, mid = width * .5f;
    if (r.phase == Phase::Running) {
        if (r.damageFlash > 0)
            rect(0, 0, width, 390, red, r.damageFlash * .45f);
        // Keep the arena visible. Health and progress are anchored to the margins.
        rect(l, 19, 146, 26, black, .65f);
        label(l + 7, 32, 14, number(r.hp), white);
        for (int i = 0; i < 10; i++) {
            rect(l + 38 + 10 * i, 29, 8, 6, 0x513233);
            rect(l + 38 + 10 * i, 29, 8 * std::clamp((r.hp - i * 10) / 10.f, 0.f, 1.f), 6,
                 r.hp < 30 ? red : orange);
        }
        rect(l, 46, 146, 2, black, .72f);
        rect(l, 46, 146 * std::min(1.f, float(r.xp) / r.required()), 2, white);
        int seconds = int(r.time);
        std::string timer =
            number(seconds / 60) + ":" + (seconds % 60 < 10 ? "0" : "") + number(seconds % 60);
        rect(mid - 70, 19, 140, 26, black, .64f);
        label(mid, 32, 12,
              r.wave == 3 ? "BREACH BOSS" : ("WAVE   0" + number(r.wave) + "     /     " + timer), white,
              middle);
        if (r.wave == 3)
            for (auto &e : r.enemies)
                if (e.alive() && e.type == Host::Crown) {
                    rect(mid - 70, 46, 140, 4, 0x242123);
                    rect(mid - 70, 46, 140 * float(e.health) / Run::bossHealth, 4, 0xbaff24);
                }
        rect(b - 124, 19, 124, 26, black, .65f);
        label(b - 82, 32, 12, number(r.kills) + (r.kills == 1 ? "   KILL" : "   KILLS"), white, middle);
        rect(b - 41, 25, 1, 14, white, .4f);
        for (int j : {-1, 1})
            rect(b - 22 + j * 4, 26, 4, 12, white);
        for (int j : {-1, 1}) {
            rect(mid + j * 10 - 3, 194, 6, 2, white);
            rect(mid - 1, 195 + j * 10 - 3, 2, 6, white);
        }
        circle({mid, 195}, 2, r.target() < 0 ? white : orange, 0);
        Vec base = stick < 0 ? Vec{l + 53, 300} : home;
        circle(base, 43, black, 0, .37f);
        circle(base, 43, white, 1.3f, .6f);
        circle(stick < 0 ? base : cursor, 18, white, 0, .33f);
        circle(stick < 0 ? base : cursor, 18, white, 1.5f, .85f);
        Vec nova{b - 44, 300};
        circle(nova, 38, black, 0, .5f);
        circle(nova, 37, r.recharge > 0 ? white : orange, 2, .95f);
        if (r.recharge <= 0)
            for (int j = 0; j < 12; j++) {
                Vec dir = heading(j * .5235988f);
                line(nova + dir * 11, nova + dir * (j % 3 ? 16 : 21), orange);
            }
        if (r.recharge <= 0)
            circle(nova, 7, white, 2);
        else
            label(nova.x, nova.y, 21, number(int(std::ceil(r.recharge))), white, middle);
        if (r.time < 3)
            label(nova.x, 352, 11, "NOVA", white, middle);

        if (r.time < 1.6f && look < 0 && stick < 0) {
            rect(mid - 113, 326, 226, 28, black, .8f);
            label(mid, 340, 11, "DRAG TO TURN    /    AUTO-FIRE", white, middle);
        }
        // A needle on the sight ring warns about threats outside the view.
        for (const auto &e : r.enemies)
            if (e.alive()) {
                Vec delta = e.position - r.player;
                Vec d = delta.unit();
                if (d.dot(r.facing()) < .57f && delta.length() < 8) {
                    Vec bearing{d.dot(r.facing().right()), -d.dot(r.facing())};
                    Vec p = Vec{mid, 195} + bearing * 64;
                    for (float side : {-1.f, 1.f})
                        line(p + bearing * 7, p + bearing.right() * (side * 4), orange);
                }
            }
        return;
    }
    if (r.phase == Phase::Draft) {
        rect(0, 0, width, 390, black, .82f);
        label(mid, 54, 13, "LEVEL 0" + number(r.level) + "    /    PYRE AUGMENTS", orange, middle);
        label(mid, 93, 33, "CHOOSE AN UPGRADE", white, middle);
        const char *names[] = {"EMBER CORE", "OVERDRIVE", "FIELD PATCH"};
        const char *desc[] = {"+2 damage", "30% less delay", "Heal 40 + ready Nova"};
        float w = (b - l) / 3;
        for (int i = 0; i < 3; i++) {
            float x = l + i * w + 6;
            rect(x, 140, w - 12, 156, 0x29232a);
            rect(x, 140, w - 12, 4, orange);
            label(x + 16, 169, 14, "0" + number(i + 1), orange);
            label(x + 16, 210, 18, names[i]);
            label(x + 16, 235, 12, desc[i]);
            label(x + 16, 274, 11, "EQUIP   +", orange);
        }
        return;
    }
    rect(0, 0, width, 390, black, .39f);
    rect(0, 0, l + 307, 390, black, .85f);
    rect(l, 63, 29, 3, orange);
    label(l + 40, 65, 11, "DEADROT    /    ASHGATE", orange);
    if (r.phase == Phase::Ready) {
        label(l, 122, 48, "SCOURGE");
        label(l, 169, 48, "SURVIVORS", orange);
        label(l, 217, 14, "Hold the gate. Sever the Choir.");
        label(l, 239, 12, "Move left thumb   /   Turn right thumb");
    } else {
        label(l, 130, 33,
              r.phase == Phase::Cleared ? "GATE HELD"
              : r.phase == Phase::Lost  ? "OVERRUN"
                                        : "PAUSED");
        label(l, 173, 16, number(r.kills) + " KILLS     /     LV " + number(r.level), orange);
        label(l, 208, 13, "BEST    " + number(best) + " KILLS");
    }
    rect(l, 274, 237, 50, orange);
    label(l + 118, 299, 17,
          r.phase == Phase::Ready    ? "ENTER ASHGATE"
          : r.phase == Phase::Paused ? "RESUME"
                                     : "RUN AGAIN",
          black, middle);
}
void FieldUI::press(Run &r, int id, Vec p) {
    float l = inset + 12, b = width - l;
    if (r.phase == Phase::Draft) {
        if (p.y < 140 || p.y > 296 || p.x < l || p.x >= b)
            return;
        float w = (b - l) / 3;
        int choice = int((p.x - l) / w);
        float offset = p.x - l - choice * w;
        if (offset >= 6 && offset <= w - 6)
            r.choose(choice);
    } else if (r.phase != Phase::Running) {
        if (p.x < l || p.x > l + 237 || p.y < 274 || p.y > 324)
            return;
        cancel(r);
        if (r.phase == Phase::Paused)
            r.phase = Phase::Running;
        else
            r.start();
    } else if (p.x > b - 46 && p.y < 68) {
        cancel(r);
        r.pause();
    } else if ((p - Vec{b - 44, 300}).length() < 47)
        r.nova();
    else if (p.x < width * .45f) {
        if (stick < 0) {
            stick = id;
            home = cursor = p;
        }
    } else if (look < 0) {
        look = id;
        previous = p;
    }
}
void FieldUI::drag(Run &r, int id, Vec p) {
    if (r.phase != Phase::Running)
        return;
    if (id == stick) {
        Vec d = p - home;
        cursor = home + d * (39 / std::max(39.f, d.length()));
        r.move = {(cursor.x - home.x) / 39, (home.y - cursor.y) / 39};
    }
    if (id == look) {
        r.yaw += (p.x - previous.x) * .009f;
        previous = p;
    }
}
void FieldUI::release(Run &r, int id) {
    if (id == stick) {
        stick = -1;
        r.move = {};
    }
    if (id == look)
        look = -1;
}
void FieldUI::cancel(Run &r) {
    stick = look = -1;
    r.move = {};
}
} // namespace ashgate
