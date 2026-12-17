#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Game.h"
#include "Phone.h"
#include "Redline.generated.h"

UCLASS()
class ARedlineMode : public AGameModeBase {
    GENERATED_BODY()
  public:
    ARedlineMode();
};

UCLASS()
class ARedlineHUD : public AHUD {
    GENERATED_BODY()
  public:
    void DrawHUD() override;

  private:
    field::Phone<field::Redline> Session;
};
