#include "Scourge.h"
#include "UnrealClient.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/App.h"
#include "Misc/CoreDelegates.h"
#include "ProceduralMeshComponent.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Scourge, "Scourge");

namespace {
FVector InWorld(ashgate::Point P) {
    return FVector(P.y, P.x, P.z) * 100;
}
// A gradient outside the foundry keeps the horizon readable without a sky light.
void AddSky(ashgate::Mesh &Mesh) {
    for (int I = 0; I < 32; ++I) {
        auto A = ashgate::heading(I * UE_TWO_PI / 32) * 48;
        auto B = ashgate::heading((I + 1) * UE_TWO_PI / 32) * 48;
        ashgate::Point Dusk{.39f, .08f, .1f}, Fire{1, .54f, .24f};
        ashgate::Vertex P{{A.x, A.y, 0}, Fire}, Q{{B.x, B.y, 0}, Fire};
        ashgate::Vertex R{{B.x, B.y, 31}, Dusk}, S{{A.x, A.y, 31}, Dusk};
        ashgate::Vertex Zenith{{0, 0, 42}, Dusk};
        Mesh.insert(Mesh.end(), {P, Q, R, P, R, S, S, R, Zenith});
    }
}
FColor Pigment(const ashgate::Vertex &V) {
    auto C = V.color;
    float X = FMath::Abs(V.p.x), Y = FMath::Abs(V.p.y);
    float Edge = FMath::Max(X, Y);
    float Seam = FMath::Min(X, Y) - 2.7f;
    if (Edge < 30) {
        float Glow = FMath::Clamp((Edge - 6) * .18f, 0.f, 1.f) * (.05f + .3f / (1 + Seam * Seam));
        C = C + ashgate::Point{1, .28f, .06f} * Glow;
    }
    // VertexColor goes directly to linear emissive. Decode painted values once.
    return FLinearColor(C.x * C.x, C.y * C.y, C.z * C.z).ToFColor(false);
}
void Submit(UProceduralMeshComponent &Component, const ashgate::Mesh &Mesh) {
    TArray<FVector> Positions;
    TArray<FColor> Colors;
    const int32 Count = static_cast<int32>(Mesh.size());
    Positions.Reserve(Count);
    Colors.Reserve(Count);
    for (const auto &V : Mesh) {
        Positions.Add(InWorld(V.p));
        Colors.Add(Pigment(V));
    }
    const auto *Section = Component.GetProcMeshSection(0);
    if (Section && Section->ProcVertexBuffer.Num() == Count) {
        Component.UpdateMeshSection(0, Positions, {}, {}, Colors, {});
    } else {
        TArray<int32> Indices;
        Indices.Reserve(Count);
        for (int32 I = 0; I < Count; ++I)
            Indices.Add(I);
        Component.CreateMeshSection(0, Positions, Indices, {}, {}, Colors, {}, false);
    }
}
} // namespace
AScourgeMode::AScourgeMode() {
    DefaultPawnClass = nullptr;
    HUDClass = AScourgeHUD::StaticClass();
}
void AScourgeHUD::BeginPlay() {
    Super::BeginPlay();
    Run.start();
    Run.phase = ashgate::Phase::Ready;
    GConfig->GetInt(TEXT("Ashgate"), TEXT("Best"), Best, GGameUserSettingsIni);
    Camera = GetWorld()->SpawnActor<ACameraActor>();
    Camera->GetCameraComponent()->bConstrainAspectRatio = false;
    PlayerOwner->bAutoManageActiveCameraTarget = false;
    PlayerOwner->SetViewTarget(Camera);
    auto *Ink = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/M_Ashgate.M_Ashgate"));
    if (!Ink)
        UE_LOG(LogTemp, Fatal, TEXT("Generate M_Ashgate using Tools/material.py before play"));
    auto MakeMesh = [this, Ink]() {
        auto *Part = NewObject<UProceduralMeshComponent>(this);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCastShadow(false);
        Part->SetMaterial(0, Ink);
        Part->RegisterComponent();
        return Part;
    };
    // HUD actors are normally hidden in the world. Mesh coordinates are absolute.
    SetActorHiddenInGame(false);
    ashgate::Mesh Stage;
    ashgate::foundry(Stage);
    AddSky(Stage);
    Submit(*MakeMesh(), Stage);
    Characters = MakeMesh();
    UpdateView();
    EnableInput(PlayerOwner);
    InputComponent->BindTouch(IE_Pressed, this, &AScourgeHUD::Press);
    InputComponent->BindTouch(IE_Repeat, this, &AScourgeHUD::Drag);
    InputComponent->BindTouch(IE_Released, this, &AScourgeHUD::Release);
    FCoreDelegates::ApplicationWillDeactivateDelegate.AddUObject(this, &AScourgeHUD::Suspend);
    FCoreDelegates::ApplicationWillEnterBackgroundDelegate.AddUObject(this, &AScourgeHUD::Suspend);
}
void AScourgeHUD::EndPlay(const EEndPlayReason::Type Reason) {
    FCoreDelegates::ApplicationWillDeactivateDelegate.RemoveAll(this);
    FCoreDelegates::ApplicationWillEnterBackgroundDelegate.RemoveAll(this);
    if (IsValid(Camera))
        Camera->Destroy();
    Super::EndPlay(Reason);
}
void AScourgeHUD::Suspend() {
    UI.cancel(Run);
    Run.pause();
}
void AScourgeHUD::Press(ETouchIndex::Type Finger, FVector Location) {
    UI.press(Run, Finger, {float(Location.X / Scale), float(Location.Y / Scale)});
}
void AScourgeHUD::Drag(ETouchIndex::Type Finger, FVector Location) {
    UI.drag(Run, Finger, {float(Location.X / Scale), float(Location.Y / Scale)});
}
void AScourgeHUD::Release(ETouchIndex::Type Finger, FVector Location) {
    UI.release(Run, Finger);
}
void AScourgeHUD::UpdateView() {
    Camera->SetActorLocationAndRotation(InWorld({Run.player.x, Run.player.y, ashgate::eye(Run)}),
                                        FRotator(-3.16, FMath::RadiansToDegrees(Run.yaw), 0));
    ashgate::actors(Geometry, Run);
    Submit(*Characters, Geometry);
}
void AScourgeHUD::Tick(float DeltaSeconds) {
    Super::Tick(DeltaSeconds);
#if WITH_EDITOR
    // Exercise the same entry point as a tap in a standalone editor game.
    if (Characters && FParse::Param(FCommandLine::Get(), TEXT("AshgateSmoke")) &&
        !GetWorld()->IsPlayInEditor()) {
        if (Run.phase == ashgate::Phase::Ready && GetWorld()->GetTimeSeconds() > 2) {
            UI.press(Run, 0, {UI.inset + 120, 300});
            UE_LOG(LogTemp, Display, TEXT("Ashgate run started"));
        }
        if (Run.time >= 1.5f && Run.yaw == 0) {
            UI.press(Run, 1, {540, 190});
            UI.drag(Run, 1, {490, 190});
            UI.release(Run, 1);
        }
        if (Run.time >= 1.8f && !Captured) {
            if (FApp::CanEverRender())
                FScreenshotRequest::RequestScreenshot(TEXT("Ashgate.png"), false, false);
            Captured = true;
        }
        if (Captured && !FScreenshotRequest::IsScreenshotRequested() && Run.time >= 2.2f) {
            UE_LOG(LogTemp, Display, TEXT("Ashgate smoke complete, shots=%d kills=%d"), Run.shots, Run.kills);
            FPlatformMisc::RequestExitWithStatus(false, Run.shots > 0 && Run.kills > 0 ? 0 : 1);
        }
    }
#endif
    if (!Characters || Run.phase != ashgate::Phase::Running)
        return;
    Run.advance(DeltaSeconds);
    if (Run.phase != ashgate::Phase::Running)
        UI.cancel(Run);
#if WITH_EDITOR
    if (FParse::Param(FCommandLine::Get(), TEXT("AshgateSmoke"))) {
        UpdateView();
        return;
    }
#endif
    if (Run.kills > Best) {
        Best = Run.kills;
        GConfig->SetInt(TEXT("Ashgate"), TEXT("Best"), Best, GGameUserSettingsIni);
        GConfig->Flush(false, GGameUserSettingsIni);
    }
    UpdateView();
}
void AScourgeHUD::DrawHUD() {
    Super::DrawHUD();
    if (!Canvas || !Camera || !Canvas->SizeY)
        return;
    Scale = Canvas->SizeY / 390.f;
    UI.width = Canvas->SizeX / Scale;
    UI.inset = UI.width > 770 ? 60 : 24;
    Camera->GetCameraComponent()->SetFieldOfView(
        2 * FMath::RadiansToDegrees(FMath::Atan(UI.width / (390 * 1.72f))));
    UI.layout(Run, Best);
    UFont *Font = GEngine->GetLargeFont();
    for (const auto &I : UI.items) {
        float X = I.x * Scale, Y = I.y * Scale, W = I.w * Scale, H = I.h * Scale;
        FLinearColor Color = FLinearColor::FromSRGBColor(FColor(I.color | 0xff000000));
        Color.A = I.alpha;
        switch (I.kind) {
        case ashgate::Element::Block:
            DrawRect(Color, X, Y, W, H);
            break;
        case ashgate::Element::Label: {
            FString Caption = UTF8_TO_TCHAR(I.text.c_str());
            float TextW = 0, TextH = 0;
            GetTextSize(Caption, TextW, TextH, Font);
            float Ratio = W / FMath::Max(1.f, TextH);
            DrawText(Caption, Color, X - TextW * Ratio * I.h * .5f, Y - W * .5f, Font, Ratio);
            break;
        }
        case ashgate::Element::Circle: {
            if (!I.h) {
                for (int32 Row = 0; Row < 2 * W; Row++) {
                    float D = Row - W;
                    float Half = FMath::Sqrt(FMath::Max(0.f, W * W - D * D));
                    DrawRect(Color, X - Half, Y + D, 2 * Half, 1);
                }
            } else {
                FVector2D Last(X + W, Y);
                for (int32 N = 1; N <= 48; ++N) {
                    float Angle = N * UE_TWO_PI / 48;
                    FVector2D Next(X + W * FMath::Cos(Angle), Y + W * FMath::Sin(Angle));
                    DrawLine(Last.X, Last.Y, Next.X, Next.Y, Color, H);
                    Last = Next;
                }
            }
            break;
        }
        case ashgate::Element::Line:
            DrawLine(X, Y, W, H, Color, 2 * Scale);
            break;
        }
    }
}
