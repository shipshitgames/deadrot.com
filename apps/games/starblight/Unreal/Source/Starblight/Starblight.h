#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Game.h"
#include "Phone.h"
#include "Starblight.generated.h"

UCLASS()
class AStarblightMode : public AGameModeBase {
    GENERATED_BODY()
  public:
    AStarblightMode();
};

UCLASS()
class AStarblightHUD : public AHUD {
    GENERATED_BODY()
  public:
    void DrawHUD() override;

  private:
    field::Phone<field::Starblight> Session;
};
