#include "Rothulk.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Rothulk, "Rothulk");

ARothulkMode::ARothulkMode() {
    DefaultPawnClass = nullptr;
    HUDClass = ARothulkHUD::StaticClass();
}

void ARothulkHUD::DrawHUD() {
    Super::DrawHUD();
    if (Canvas && PlayerOwner) {
        PlayerOwner->bShowMouseCursor = true;
        Session.draw(*this, *Canvas, *PlayerOwner, Canvas->SizeX, Canvas->SizeY, GetWorld()->GetDeltaSeconds());
    }
}
