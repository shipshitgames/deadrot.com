#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Game.h"
#include "Phone.h"
#include "Brawl.generated.h"

UCLASS()
class ABrawlMode : public AGameModeBase {
    GENERATED_BODY()
  public:
    ABrawlMode();
};

UCLASS()
class ABrawlHUD : public AHUD {
    GENERATED_BODY()
  public:
    void DrawHUD() override;

  private:
    field::Phone<field::Brawl> Session;
};
