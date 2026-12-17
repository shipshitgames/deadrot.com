#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Game.h"
#include "Phone.h"
#include "Warline.generated.h"

UCLASS()
class AWarlineMode : public AGameModeBase {
    GENERATED_BODY()
  public:
    AWarlineMode();
};

UCLASS()
class AWarlineHUD : public AHUD {
    GENERATED_BODY()
  public:
    void DrawHUD() override;

  private:
    field::Phone<field::Warline> Session;
};
