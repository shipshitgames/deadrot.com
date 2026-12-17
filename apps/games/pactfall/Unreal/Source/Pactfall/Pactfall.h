#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Game.h"
#include "Phone.h"
#include "Pactfall.generated.h"

UCLASS()
class APactfallMode : public AGameModeBase {
    GENERATED_BODY()
  public:
    APactfallMode();
};

UCLASS()
class APactfallHUD : public AHUD {
    GENERATED_BODY()
  public:
    void DrawHUD() override;

  private:
    field::Phone<field::Pactfall> Session;
};
