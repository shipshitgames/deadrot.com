#pragma once
#include "CanvasItem.h"
#include "Engine/Font.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Misc/ConfigCacheIni.h"
#include "Field.h"
#include "Engine/Texture2D.h"
#include "ImageUtils.h"
#include "UObject/StrongObjectPtr.h"

namespace field {
struct Display final : Screen {
    AHUD &hud;
    UCanvas &canvas;
    float scale, ox, oy;
    Display(AHUD &owner, UCanvas &target, float w, float h)
        : hud(owner), canvas(target), scale(FMath::Min(w / 1000.f, h / 500.f)), ox((w - 1000 * scale) / 2),
          oy((h - 500 * scale) / 2) {}
    static FLinearColor tint(unsigned c) { return FLinearColor::FromSRGBColor(FColor(c >> 16, c >> 8, c)); }
    void box(float x, float y, float w, float h, unsigned c) override {
        hud.DrawRect(tint(c), ox + x * scale, oy + y * scale, w * scale, h * scale);
    }
    void text(float x, float y, float h, const std::string &s, unsigned c = bone) override {
        const FSlateFontInfo font(GEngine->GetLargeFont(), h * scale * .58f,
                                  h >= 25 || c == ink ? TEXT("Bold") : TEXT("Regular"));
        FCanvasTextItem item(FVector2D(ox + x * scale, oy + y * scale),
                             FText::FromString(UTF8_TO_TCHAR(s.c_str())), font, tint(c));
        canvas.DrawItem(item);
    }
    void line(float x, float y, float u, float v, float w, unsigned c) override {
        hud.DrawLine(ox + x * scale, oy + y * scale, ox + u * scale, oy + v * scale, tint(c), w * scale);
    }
};
template <class Game> struct Phone {
    Game game;
    TStrongObjectPtr<UTexture2D> cover;
    bool paused = false;
    static bool inside(Touch t, float x, float y, float w, float h) {
        return t.tap && t.x >= x && t.x <= x + w && t.y >= y && t.y <= y + h;
    }
    void menu(Display &d, float w, float h) {
        if (cover.IsValid()) {
            float ratio = FMath::Max(w / cover->GetSizeX(), h / cover->GetSizeY());
            float width = cover->GetSizeX() * ratio, height = cover->GetSizeY() * ratio;
            d.hud.DrawTextureSimple(cover.Get(), (w - width) / 2, (h - height) / 2, ratio);
        }
        for (int i = 0; i < 64; i++) {
            float fade = 1.f - i / 64.f;
            d.hud.DrawRect(FLinearColor(.002f, .003f, .006f, .92f * fade), i * w / 64, 0, w / 64, h);
        }
        const unsigned accent = Game::accent;
        d.box(62, 62, 32, 5, accent);
        d.text(106, 53, 21, "DEAD ROT    /    " + std::string(Game::category), bone);
        d.text(60, 114, 74,
               paused      ? "PAUSED"
               : game.over ? (game.won ? "VICTORY" : "DEFEAT")
                           : Game::name,
               bone);
        d.text(64, 206, 26,
               game.over ? "Score  " + to_string(game.score) + "     Best  " + to_string(best) : Game::goal);
        d.box(62, 302, 300, 67, accent);
        d.text(83, 322, 25, paused ? "RESUME" : game.over ? "PLAY AGAIN" : Game::action, ink);
        d.line(325, 328, 333, 336, 3, ink);
        d.line(333, 336, 325, 344, 3, ink);
        d.hud.DrawRect(FLinearColor(0, 0, 0, .8f), 0, d.oy + 413 * d.scale, w, h);
        d.text(63, 433, 22, Game::hint);
        if (paused || game.over)
            d.text(400, 322, 24, "MAIN MENU");
        else if (best > 0)
            d.text(400, 322, 24, "BEST   " + to_string(best), gold);
    }
    bool active = false, pressed = false;
    float elapsed = 0, lock = 0;
    int best = -1;
    void draw(AHUD &hud, UCanvas &canvas, APlayerController &pc, float w, float h, float dt) {
        if (w <= 0 || h <= 0)
            return;
        Display d(hud, canvas, w, h);
        if (best < 0) {
            cover.Reset(FImageUtils::ImportFileAsTexture2D(
                FPaths::ProjectDir() / TEXT("Build/IOS/Resources/Graphics/LaunchScreenIOS.png")));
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
        if (active && inside(t, 56, 9, 64, 54)) {
            paused = true;
            active = false;
            lock = .2f;
        }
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
        } else if (lock <= 0 && (paused || game.over) && inside(t, 382, 302, 200, 67)) {
            game = Game{};
            paused = false;
        } else if (lock <= 0 && inside(t, 62, 302, 300, 67)) {
            if (!paused)
                game = Game{};
            paused = false;
            active = true;
            elapsed = 0;
        }
        if (!active) {
            menu(d, w, h);
            return;
        }
        game.paint(d);
        d.box(69, 23, 6, 20, bone);
        d.box(81, 23, 6, 20, bone);
        d.text(114, 22, 22, Game::name);
        d.text(730, 22, 20, "SCORE  " + to_string(game.score) + "    BEST  " + to_string(best), gold);
    }
};
} // namespace field
