#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Ashgate.h"
#include "FieldUI.h"
#include "Scourge.generated.h"

class ACameraActor;
class UProceduralMeshComponent;

UCLASS()
class AScourgeMode : public AGameModeBase {
    GENERATED_BODY()
  public:
    AScourgeMode();
};

UCLASS()
class AScourgeHUD : public AHUD {
    GENERATED_BODY()
  public:
    virtual void BeginPlay() override;
    virtual void DrawHUD() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

  private:
    UPROPERTY()
    TObjectPtr<ACameraActor> Camera;
    UPROPERTY()
    TObjectPtr<UProceduralMeshComponent> Characters;
    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> Hosts;
    ashgate::Run Run;
    ashgate::Preferences SavedOptions;
    bool AutomatedRun = false;
    void SaveOptions();
    void DesktopInput();
    void SyncCursor();
    bool MouseCaptured = true;
    ashgate::FieldUI UI;
    ashgate::Mesh Geometry;
#if WITH_EDITOR
    int32 InputFrame = 0;
    bool DesktopPassed = false;
    void TestDesktopInput();
    void CaptureGlove();
#endif
    bool Captured = false;
    int32 Best = 0;
    float Scale = 1;
    void Suspend();
    void Press(ETouchIndex::Type Finger, FVector Location);
    void Drag(ETouchIndex::Type Finger, FVector Location);
    void Release(ETouchIndex::Type Finger, FVector Location);
    void UpdateView();
};
