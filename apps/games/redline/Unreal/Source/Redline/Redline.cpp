#include "Redline.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Redline, "Redline");

ARedlineMode::ARedlineMode() {
    DefaultPawnClass = nullptr;
    HUDClass = ARedlineHUD::StaticClass();
}

void ARedlineHUD::DrawHUD() {
    Super::DrawHUD();
    if (Canvas && PlayerOwner) {
        PlayerOwner->bShowMouseCursor = true;
        Session.draw(*this, *Canvas, *PlayerOwner, Canvas->SizeX, Canvas->SizeY, GetWorld()->GetDeltaSeconds());
    }
}
