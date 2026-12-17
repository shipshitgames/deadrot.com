#pragma once
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Misc/ConfigCacheIni.h"
#include "Field.h"

namespace field {
struct Display final : Screen {
    AHUD &hud;
    float scale, ox, oy;
    Display(AHUD &owner, float w, float h)
        : hud(owner), scale(FMath::Min(w / 1000.f, h / 500.f)), ox((w - 1000 * scale) / 2),
          oy((h - 500 * scale) / 2) {}
    static FLinearColor tint(unsigned c) { return FLinearColor::FromSRGBColor(FColor(c >> 16, c >> 8, c)); }
    void box(float x, float y, float w, float h, unsigned c) override {
        hud.DrawRect(tint(c), ox + x * scale, oy + y * scale, w * scale, h * scale);
    }
    void text(float x, float y, float h, const std::string &s, unsigned c = bone) override {
        auto *font = GEngine->GetLargeFont();
        float w0 = 0, h0 = 0;
        const FString str = UTF8_TO_TCHAR(s.c_str());
        hud.GetTextSize(str, w0, h0, font);
        hud.DrawText(str, tint(c), ox + x * scale, oy + y * scale, font, h * scale / FMath::Max(1.f, h0));
    }
    void line(float x, float y, float u, float v, float w, unsigned c) override {
        hud.DrawLine(ox + x * scale, oy + y * scale, ox + u * scale, oy + v * scale, tint(c), w * scale);
    }
};
template <class Game> struct Phone {
    Game game;
    bool active = false, pressed = false;
    float elapsed = 0, lock = 0;
    int best = -1;
    void draw(AHUD &hud, APlayerController &pc, float w, float h, float dt) {
        if (w <= 0 || h <= 0)
            return;
        Display d(hud, w, h);
        if (best < 0) {
            best = 0;
            GConfig->GetInt(TEXT("Field"), TEXT("Best"), best, GGameUserSettingsIni);
        }
        float x = 0, y = 0;
        bool down = false;
        pc.GetInputTouchState(ETouchIndex::Touch1, x, y, down);
        if (!down && pc.IsInputKeyDown(EKeys::LeftMouseButton))
            down = pc.GetMousePosition(x, y);
        Touch t{(x - d.ox) / d.scale, (y - d.oy) / d.scale, down, down && !pressed};
        pressed = down;
        dt = FMath::Clamp(dt, 0.f, .1f);
        lock -= dt;
        d.box(0, 0, 1000, 500, ink);
        if (active) {
            elapsed += dt;
            constexpr float step = 1.f / 60;
            while (elapsed >= step && !game.over) {
                game.update(step, t);
                elapsed -= step;
                t.tap = false;
            }
            if (t.tap && !game.over)
                game.update(0, t);
            if (game.over) {
                active = false;
                lock = .55f;
                if (game.score > best) {
                    best = game.score;
                    GConfig->SetInt(TEXT("Field"), TEXT("Best"), best, GGameUserSettingsIni);
                    GConfig->Flush(false, GGameUserSettingsIni);
                }
            }
        } else if (t.tap && lock <= 0) {
            game = Game{};
            active = true;
            elapsed = 0;
        }
        game.paint(d);
        d.text(60, 22, 22, Game::name);
        d.text(745, 22, 20, "SCORE  " + to_string(game.score) + "    BEST  " + to_string(best), gold);
        if (!active) {
            d.box(95, 122, 810, 254, ink);
            d.box(95, 122, 8, 254, Game::accent);
            d.text(140, 148, 52, game.over ? (game.won ? "VICTORY" : "DEFEAT") : Game::name, Game::accent);
            d.text(140, 224, 22, Game::hint);
            d.text(140, 303, 25, game.over ? "TAP TO RETRY" : "TAP TO BEGIN", gold);
        }
    }
};
} // namespace field
