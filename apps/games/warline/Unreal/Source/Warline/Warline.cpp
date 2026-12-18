#include "Warline.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Warline, "Warline");

AWarlineMode::AWarlineMode() {
    DefaultPawnClass = nullptr;
    HUDClass = AWarlineHUD::StaticClass();
}

void AWarlineHUD::DrawHUD() {
    Super::DrawHUD();
    if (Canvas && PlayerOwner) {
        PlayerOwner->bShowMouseCursor = true;
        Session.draw(*this, *Canvas, *PlayerOwner, Canvas->SizeX, Canvas->SizeY, GetWorld()->GetDeltaSeconds());
    }
}
