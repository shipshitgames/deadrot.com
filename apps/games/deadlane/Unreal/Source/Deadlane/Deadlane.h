#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Game.h"
#include "Phone.h"
#include "Deadlane.generated.h"

UCLASS()
class ADeadlaneMode : public AGameModeBase {
    GENERATED_BODY()
  public:
    ADeadlaneMode();
};

UCLASS()
class ADeadlaneHUD : public AHUD {
    GENERATED_BODY()
  public:
    void DrawHUD() override;

  private:
    field::Phone<field::Deadlane> Session;
};
