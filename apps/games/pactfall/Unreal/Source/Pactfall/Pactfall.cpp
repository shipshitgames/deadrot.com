#include "Pactfall.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Pactfall, "Pactfall");

APactfallMode::APactfallMode() {
    DefaultPawnClass = nullptr;
    HUDClass = APactfallHUD::StaticClass();
}

void APactfallHUD::DrawHUD() {
    Super::DrawHUD();
    if (Canvas && PlayerOwner) {
        PlayerOwner->bShowMouseCursor = true;
        Session.draw(*this, *Canvas, *PlayerOwner, Canvas->SizeX, Canvas->SizeY, GetWorld()->GetDeltaSeconds());
    }
}
