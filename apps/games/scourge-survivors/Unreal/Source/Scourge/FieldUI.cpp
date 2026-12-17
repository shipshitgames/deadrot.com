#include "FieldUI.h"
namespace ashgate {
namespace {
constexpr unsigned orange = 0xff7028, white = 0xffefda, black = 0x100e13, red = 0xe83e28;
constexpr int middle = 1;
bool choosing(const Run &r) {
    return r.phase == Phase::Ready || r.phase == Phase::Lost || r.phase == Phase::Cleared;
}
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
void FieldUI::arc(Vec p, float radius, unsigned c, float stroke, float fill, float a) {
    if (fill > .005f)
        items.push_back({Element::Arc, p.x, p.y, radius, stroke, c, a, {}, std::clamp(fill, 0.f, 1.f)});
}
void FieldUI::line(Vec a, Vec b, unsigned c, float opacity) {
    items.push_back({Element::Line, a.x, a.y, b.x, b.y, c, opacity, {}});
}
void FieldUI::image(float x, float y, float w, float h, std::string name) {
    items.push_back({Element::Image, x, y, w, h, 0xffffff, 1, std::move(name)});
}
FieldUI::Card FieldUI::card(int index) const {
    float pitch = std::min(70.f, (width - 2 * (inset + 12) - 261 + 8) / 4);
    float left = width - inset - 12 - pitch * 4 + 8;
    return {left + index * pitch, pitch - 8};
}
void FieldUI::fighters(const Run &r) {
    float left = card(0).x;
    rect(left - 10, cardTop - 30, width - left + 10, 390 - cardTop + 30, black, .81f);
    label(left, cardTop - 15, 11, "CHOOSE YOUR PYRE", orange);
    for (int i = 0; i < 4; ++i) {
        auto [x, w] = card(i);
        bool chosen = i == r.options.fighter;
        float h = w * 1.5f;
        if (chosen)
            rect(x - 2, cardTop - 2, w + 4, h + 30, orange);
        image(x, cardTop, w, h, roster[i].name);
        if (!chosen)
            rect(x, cardTop, w, h, black, .5f);
        rect(x, cardTop + h, w, 26, chosen ? orange : 0x28252a);
        label(x + w * .5f, cardTop + h + 13, 13, roster[i].name, chosen ? black : white, middle);
    }
    float y = cardTop + card(0).w * 1.5f + 26;
    label(left, y + 17, 15, r.fighter().role);
    label(left, y + 35, 12, r.fighter().trait, orange);
}
void FieldUI::layout(const Run &r, int best) {
    items.clear();
    float l = inset + 12, b = width - l, mid = width * .5f;
    // Dim the arena independently of text, the reticle and touch controls.
    if (r.options.brightness < 2)
        rect(0, 0, width, 390, 0x03050a, r.options.brightness == 0 ? .4f : .15f);
    if (r.phase == Phase::Running) {
        if (r.damageFlash > 0)
            rect(0, 0, width, 390, red, r.damageFlash * (r.options.reducedMotion ? .065f : .22f));
        // Comic-ink top-left health & XP plate
        rect(l - 4, 17, 142, 26, black, .74f);
        rect(l - 4, 17, 3, 26, r.hp * 10 < r.fighter().health * 3 ? red : orange);
        for (int i = 0; i < 5; i++) {
            rect(l + 3 + 21 * i, 22, 19, 8, 0x262028, .9f);
            rect(l + 3 + 21 * i, 22, 19 * std::clamp(5.f * r.hp / r.fighter().health - i, 0.f, 1.f), 8,
                 r.hp * 10 < r.fighter().health * 3 ? red : 0xff5018 + i * 0x000e00);
        }
        label(l + 112, 26, 15, number(r.hp), white);
        rect(l + 3, 35, 103, 3, 0x262028, .9f);
        rect(l + 3, 35, 103 * std::min(1.f, float(r.xp) / r.required()), 3, orange);
        int seconds = int(r.time);
        std::string timer =
            number(seconds / 60) + ":" + (seconds % 60 < 10 ? "0" : "") + number(seconds % 60);
        rect(mid - 66, 17, 132, 22, black, .74f);
        rect(mid - 66, 17, 132, 2, r.wave == 3 ? 0xbaff24 : orange);
        label(mid, 29, 11,
              r.wave == 3 ? "BREACH BOSS" : ("WAVE   0" + number(r.wave) + "     /     " + timer), white,
              middle);
        if (r.wave == 3)
            for (auto &e : r.enemies)
                if (e.alive() && e.type == Host::Crown) {
                    rect(mid - 74, 44, 148, 8, black, .82f);
                    rect(mid - 72, 46, 144 * float(e.health) / Run::bossHealth, 4, 0xbaff24);
                }
        if (r.warning.remaining > 0) {
            // Gate bearings rotate with the camera. Down means behind the player.
            auto warn = [&](maps::GateId id, float x, const char *name) {
                Vec d = (maps::foundryMap.gates[id].center - r.player).unit();
                Vec bearing{d.dot(r.facing().right()), -d.dot(r.facing())};
                Vec center{x - 38, 70};
                rect(x - 53, 58, 106, 24, black, .94f);
                rect(x - 53, 80, 106, 2, orange);
                label(x + 10, 70, 13, name, white, middle);
                line(center - bearing * 7, center + bearing * 7, orange);
                for (float side : {-1.f, 1.f})
                    line(center + bearing * 7, center + bearing.right() * (side * 5), orange);
            };
            warn(maps::West, mid - (r.warning.pincer ? 55 : 0), "WEST RUSH");
            if (r.warning.pincer)
                warn(maps::East, mid + 55, "EAST RUSH");
        }
        rect(b - 114, 17, 114, 22, black, .74f);
        rect(b - 3, 17, 3, 22, orange);
        label(b - 78, 29, 11, number(r.kills) + (r.kills == 1 ? "   KILL" : "   KILLS"), white, middle);
        rect(b - 41, 22, 1, 12, white, .4f);
        for (int j : {-1, 1})
            rect(b - 22 + j * 4, 23, 3, 10, white);
        if (r.streak >= 2 && r.streakTimer > 0) {
            rect(b - 114, 43, 74, 16, black, .78f);
            rect(b - 114, 43, 2, 16, orange);
            label(b - 77, 51, 10, "x" + number(r.streak) + "  STREAK", orange, middle);
        }
        // Dynamic DOOM reticle + diagonal X hitmarker on hit/kill
        float spread = 10.f + r.recoil * 130.f;
        bool locked = r.target() >= 0;
        unsigned retColor = locked ? orange : white;
        for (int j : {-1, 1}) {
            rect(mid + j * spread - 3, 194, 6, 2, retColor);
            rect(mid - 1, 195 + j * spread - 3, 2, 6, retColor);
        }
        circle({mid, 195}, 2, retColor, 0);
        if (r.hitMarker > 0) {
            unsigned hmColor = r.hitKill ? orange : white;
            float hmAlpha = std::min(1.f, r.hitMarker * 7.f);
            float inner = r.hitKill ? 5.f : 4.f, outer = r.hitKill ? 13.f : 10.f;
            for (float sx : {-1.f, 1.f})
                for (float sy : {-1.f, 1.f})
                    line({mid + sx * inner, 195 + sy * inner}, {mid + sx * outer, 195 + sy * outer},
                         hmColor, hmAlpha);
        }
        if (!desktop) {
            if (!r.options.automatic) {
                Vec castPos{b - 135, 300};
                float castFill = 1.f - r.cooldown / std::max(.01f, r.interval);
                circle(castPos, 32, black, 0, .58f);
                circle(castPos, 32, white, 1.5f, .25f);
                arc(castPos, 32, trigger < 0 ? white : orange, 3.f, castFill, .95f);
                label(castPos.x, castPos.y, 12, "FIRE", trigger < 0 ? white : orange, middle);
            }
            Vec base = stick < 0 ? Vec{l + 53, 300} : home;
            circle(base, 43, black, 0, .28f);
            circle(base, 43, white, 1.2f, .48f);
            circle(stick < 0 ? base : cursor, 17, orange, 1.4f, .88f);
        }
        // Nova button with radial cooldown ring wrapped directly AROUND the button rim
        Vec nova{desktop ? b - 22 : b - 44, 300};
        float radius = desktop ? 22.f : 31.f;
        float novaFill = 1.f - r.recharge / Run::novaCooldown;
        bool novaReady = r.recharge <= 0;
        circle(nova, radius, black, 0, .62f);
        circle(nova, radius, white, 2.f, .22f);
        arc(nova, radius, novaReady ? orange : white, 3.2f, novaFill, novaReady ? 1.f : .85f);
        float iconAlpha = novaReady ? .95f : .35f;
        constexpr unsigned iconColor = white;
        for (int j = 0; j < 8; j++) {
            Vec dir = heading(j * .785398f);
            float scale = desktop ? .72f : 1.f;
            line(nova + dir * (7.5f * scale), nova + dir * ((j % 2 ? 11.f : 15.f) * scale), iconColor,
                 iconAlpha);
        }
        circle(nova, desktop ? 4.5f : 6.f, novaReady ? orange : white, 1.6f, iconAlpha);
        if (desktop) {
            rect(nova.x - 22, 325, 44, 15, black, .72f);
            label(nova.x, 333, 10, "SPACE", novaReady ? orange : white, middle);
        }

        // Dash button with radial cooldown ring wrapped directly AROUND the button rim
        Vec dashPos = desktop ? Vec{b - 22, 224} : Vec{b - 44, 224};
        float dashRadius = desktop ? 22.f : 24.f;
        float dashFill = 1.f - r.dashCooldown / Run::dashMaxCooldown;
        bool dashReady = r.dashCooldown <= 0;
        circle(dashPos, dashRadius, black, 0, .62f);
        circle(dashPos, dashRadius, white, 2.f, .22f);
        arc(dashPos, dashRadius, dashReady ? orange : white, 3.2f, dashFill, dashReady ? 1.f : .85f);
        float dAlpha = dashReady ? .95f : .35f;
        for (float off : {-4.f, 2.f}) {
            line({dashPos.x + off - 4, dashPos.y - 6}, {dashPos.x + off + 3, dashPos.y}, white, dAlpha);
            line({dashPos.x + off + 3, dashPos.y}, {dashPos.x + off - 4, dashPos.y + 6}, white, dAlpha);
        }
        if (desktop) {
            rect(dashPos.x - 22, dashPos.y + 25, 44, 15, black, .72f);
            label(dashPos.x, dashPos.y + 33, 10, "SHIFT", dashReady ? orange : white, middle);
        }

        if (r.time < 1.6f && look < 0 && stick < 0) {
            rect(mid - 140, 87, 280, 26, black, .82f);
            rect(mid - 140, 87, 280, 2, orange);
            label(mid, 101, 10,
                  (desktop ? std::string("WASD + SHIFT DASH    /    CLICK FIRE    /    SPACE NOVA")
                           : std::string("DRAG TO AIM") +
                                 (r.options.automatic ? "    /    AUTO-FIRE" : "    /    HOLD FIRE")),
                  white, middle);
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
    if (r.phase != Phase::Ready)
        rect(0, 0, width, 390, black, .39f);
    bool cards = choosing(r) && !(settings && r.phase == Phase::Ready);
    if (r.phase == Phase::Ready) {
        for (int i = 0; i < 36; ++i) {
            float step = (l + 284) / 36;
            rect(i * step, 0, step + .1f, 390, black, .92f * std::min(1.f, (36-i) / 19.f));
        }
    } else {
        rect(0, 0, l + (cards ? 249 : 307), 390, black, .85f);
    }
    rect(l, 63, 29, 3, orange);
    label(l + 40, 65, 11, "DEADROT    /    ASHGATE", orange);
    if (r.phase == Phase::Ready) {
        image(l, 72, 230, 138, "LOGO");
        label(l, 217, 14, "Hold the gate. Sever the Choir.");
        label(l, 239, 12,
              desktop ? "WASD   Move     /     Click   Fire     /     Space   Nova"
                      : "Move left thumb   /   Turn right thumb");
    } else {
        label(l, 130, 33,
              r.phase == Phase::Cleared ? "GATE HELD"
              : r.phase == Phase::Lost  ? "OVERRUN"
                                        : "PAUSED");
        label(l, 173, 16, number(r.kills) + " KILLS     /     LV " + number(r.level), orange);
        label(l, 208, 13, "BEST    " + number(best) + " KILLS");
    }
    if (cards)
        fighters(r);
    else if (r.phase == Phase::Ready || r.phase == Phase::Paused) {
        const float x = b - 222;
        rect(x - 12, 65, 246, 256, black, .87f);
        label(x, 88, 13, "SETTINGS", orange);
        const char *names[] = {"FIRE MODE", "LOOK SPEED", "BRIGHTNESS", "MOTION"};
        const char *light[] = {"DIM", "STANDARD", "BRIGHT"};
        const std::string values[] = {
            r.options.automatic ? "AUTO" : "MANUAL", number(50 + 25 * r.options.sensitivity) + "%",
            light[r.options.brightness], r.options.reducedMotion ? "REDUCED" : "FULL"};
        for (int i = 0; i < 4; i++) {
            float y = 133 + i * 50;
            rect(x, y - 22, 222, 44, 0x28252a, .94f);
            label(x + 11, y, 11, desktop ? number(i + 1) + "   " + names[i] : names[i], white);
            label(x + 153, y, 12, values[i], orange, middle);
            label(x + 205, y, 14, ">", white, middle);
        }
    }
    if (desktop)
        label(cards ? card(0).x : b - 222, 364, 11,
              cards ? "ENTER   Play     /     1   2   3   4   Fighter" : "ENTER   Play     /     ESC   Pause");
    if (r.phase == Phase::Ready) {
        rect(l, 332, 237, 36, 0x28252a, .94f);
        label(l + 118, 350, 12, settings ? "FIGHTERS" : "SETTINGS", white, middle);
    }
    rect(l, 274, 237, 50, orange);
    label(l + 118, 299, 17,
          r.phase == Phase::Ready    ? "ENTER ASHGATE"
          : r.phase == Phase::Paused ? "RESUME"
                                     : "RUN AGAIN",
          black, middle);
}
void FieldUI::start(Run &r) {
    cancel(r);
    settings = false;
    if (r.phase == Phase::Paused)
        r.phase = Phase::Running;
    else
        r.start();
}
void FieldUI::cycleSetting(Run &r, int row) {
    auto &o = r.options;
    if (row == 0)
        o.automatic = !o.automatic;
    if (row == 1)
        o.sensitivity = (o.sensitivity + 1) % 5;
    if (row == 2)
        o.brightness = (o.brightness + 1) % 3;
    if (row == 3)
        o.reducedMotion = !o.reducedMotion;
}
void FieldUI::press(Run &r, int id, Vec p) {
    float l = inset + 12, b = width - l;
    if (r.phase == Phase::Ready && p.x >= l && p.x <= l + 237 && p.y >= 328 && p.y < 372) {
        settings = !settings;
        return;
    }
    if (choosing(r) && !(settings && r.phase == Phase::Ready)) {
        for (int i = 0; i < 4; ++i) {
            auto [x, w] = card(i);
            if (p.x >= x && p.x <= x + w && p.y >= cardTop && p.y <= cardTop + w * 1.5f + 26) {
                r.options.fighter = i;
                return;
            }
        }
    } else if ((r.phase == Phase::Ready || r.phase == Phase::Paused) && p.x >= b - 222 && p.x <= b && p.y >= 111 &&
        p.y < 311) {
        int row = int((p.y - 111) / 50);
        cycleSetting(r, row);
        return;
    }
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
        start(r);
    } else if (p.x > b - 46 && p.y < 68) {
        cancel(r);
        r.pause();
    } else if (!desktop && (p - Vec{b - 44, 300}).length() < 47)
        r.nova();
    else if (!desktop && (p - Vec{b - 44, 224}).length() < 34)
        r.dash();
    else if (!desktop && !r.options.automatic && trigger < 0 && (p - Vec{b - 135, 300}).length() < 43) {
        trigger = id;
        r.firing = true;
    } else if (p.x < width * .45f) {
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
        r.look((p.x - previous.x) * .009f, (previous.y - p.y) * .006f);
        previous = p;
    }
}
void FieldUI::release(Run &r, int id) {
    if (id == trigger) {
        trigger = -1;
        r.firing = false;
    }
    if (id == stick) {
        stick = -1;
        r.move = {};
    }
    if (id == look)
        look = -1;
}
void FieldUI::cancel(Run &r) {
    stick = look = trigger = -1;
    r.firing = false;
    r.move = {};
}
} // namespace ashgate
