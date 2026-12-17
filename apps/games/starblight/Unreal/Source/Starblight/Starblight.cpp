#include "Starblight.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Starblight, "Starblight");

AStarblightMode::AStarblightMode() {
    DefaultPawnClass = nullptr;
    HUDClass = AStarblightHUD::StaticClass();
}

void AStarblightHUD::DrawHUD() {
    Super::DrawHUD();
    if (Canvas && PlayerOwner) {
        PlayerOwner->bShowMouseCursor = true;
        Session.draw(*this, *PlayerOwner, Canvas->SizeX, Canvas->SizeY, GetWorld()->GetDeltaSeconds());
    }
}
