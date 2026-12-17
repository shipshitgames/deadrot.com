#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Game.h"
#include "Phone.h"
#include "Rothulk.generated.h"

UCLASS()
class ARothulkMode : public AGameModeBase {
    GENERATED_BODY()
  public:
    ARothulkMode();
};

UCLASS()
class ARothulkHUD : public AHUD {
    GENERATED_BODY()
  public:
    void DrawHUD() override;

  private:
    field::Phone<field::Rothulk> Session;
};
