#include "Deadlane.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Deadlane, "Deadlane");

ADeadlaneMode::ADeadlaneMode() {
    DefaultPawnClass = nullptr;
    HUDClass = ADeadlaneHUD::StaticClass();
}

void ADeadlaneHUD::DrawHUD() {
    Super::DrawHUD();
    if (Canvas && PlayerOwner) {
        PlayerOwner->bShowMouseCursor = true;
        Session.draw(*this, *PlayerOwner, Canvas->SizeX, Canvas->SizeY, GetWorld()->GetDeltaSeconds());
    }
}
