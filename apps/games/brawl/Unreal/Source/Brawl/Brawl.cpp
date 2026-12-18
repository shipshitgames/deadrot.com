#include "Brawl.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Brawl, "Brawl");

ABrawlMode::ABrawlMode() {
    DefaultPawnClass = nullptr;
    HUDClass = ABrawlHUD::StaticClass();
}

void ABrawlHUD::DrawHUD() {
    Super::DrawHUD();
    if (Canvas && PlayerOwner) {
        PlayerOwner->bShowMouseCursor = true;
        Session.draw(*this, *Canvas, *PlayerOwner, Canvas->SizeX, Canvas->SizeY, GetWorld()->GetDeltaSeconds());
    }
}
