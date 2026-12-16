#include "Scourge.h"
#include "UnrealClient.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "InputKeyEventArgs.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Engine/Canvas.h"
#include "Engine/GameViewportClient.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/App.h"
#include "Misc/CoreDelegates.h"
#include "ProceduralMeshComponent.h"
#include "ProfilingDebugging/CsvProfiler.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Scourge, "Scourge");
CSV_DEFINE_CATEGORY(Scourge, true);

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
    return FLinearColor(C.x, C.y, C.z).ToFColor(false);
}
// A new vertex count recreates the section and its render proxy. Spare vertices
// collapse onto one point, so hosts and effects can come and go within a section.
void Submit(UProceduralMeshComponent &Component, const ashgate::Mesh &Mesh, TArray<FVector> &Positions,
            TArray<FColor> &Colors) {
    CSV_SCOPED_TIMING_STAT(Scourge, Submit);
    constexpr int32 Bucket = 1536; // whole triangles
    const int32 Used = static_cast<int32>(Mesh.size());
    const auto *Section = Component.GetProcMeshSection(0);
    const int32 Held = Section ? Section->ProcVertexBuffer.Num() : 0;
    const bool Fits = Held >= Used && Held - Used < 2 * Bucket;
    const int32 Count = Fits ? Held : FMath::DivideAndRoundUp(Used, Bucket) * Bucket;
    Positions.Reset(Count);
    Colors.Reset(Count);
    for (const auto &V : Mesh) {
        Positions.Add(InWorld(V.p));
        Colors.Add(Pigment(V));
    }
    const FVector Spare = Positions[0];
    while (Positions.Num() < Count)
        Positions.Add(Spare);
    Colors.SetNumZeroed(Count);
    if (Fits) {
        Component.UpdateMeshSection(0, Positions, {}, {}, Colors, {});
    } else {
        CSV_CUSTOM_STAT(Scourge, SectionRebuilds, 1, ECsvCustomStatOp::Accumulate);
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
    Submit(*MakeMesh(), Stage, Positions, Colors);
    Characters = MakeMesh();
    auto *Model = LoadObject<UStaticMesh>(
        nullptr, TEXT("/Game/Host/scourge-host/StaticMeshes/scourge-host.scourge-host"));
    auto *Hide = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/M_Host.M_Host"));
    if (!Model || !Hide)
        UE_LOG(LogTemp, Fatal, TEXT("Rebuild the Host with Tools/unreal.sh editor"));
    for (int32 I = 0; I < ashgate::Run::capacity; ++I) {
        auto *Part = NewObject<UStaticMeshComponent>(this);
        Part->SetStaticMesh(Model);
        Part->SetMaterial(0, Hide);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCastShadow(false);
        Part->SetBoundsScale(1.35f);
        Part->RegisterComponent();
        Hosts.Add(Part);
    }
#if PLATFORM_DESKTOP
    UI.desktop = !FParse::Param(FCommandLine::Get(), TEXT("AshgateSmoke"));
#if !UE_BUILD_SHIPPING
    Bench = FParse::Param(FCommandLine::Get(), TEXT("ScourgeBench"));
    if (Bench)
        Best = 0;
    else
#endif
        SyncCursor();
#endif
#if WITH_EDITOR
    AutomatedRun = FParse::Param(FCommandLine::Get(), TEXT("AshgateSmoke")) ||
                   FParse::Param(FCommandLine::Get(), TEXT("DesktopSmoke")) ||
                   FParse::Param(FCommandLine::Get(), TEXT("PyreCapture"));
#endif
    Run.options.automatic = !UI.desktop;
    bool OwnOptions = AutomatedRun;
#if !UE_BUILD_SHIPPING
    if (Bench)
        OwnOptions = Run.options.automatic = true;
#endif
    if (!OwnOptions) {
        GConfig->GetBool(TEXT("Ashgate"), TEXT("AutoCast"), Run.options.automatic, GGameUserSettingsIni);
        GConfig->GetBool(TEXT("Ashgate"), TEXT("ReducedMotion"), Run.options.reducedMotion,
                         GGameUserSettingsIni);
        GConfig->GetInt(TEXT("Ashgate"), TEXT("Brightness"), Run.options.brightness, GGameUserSettingsIni);
        GConfig->GetInt(TEXT("Ashgate"), TEXT("Sensitivity"), Run.options.sensitivity, GGameUserSettingsIni);
        Run.options.brightness = FMath::Clamp(Run.options.brightness, 0, 2);
        Run.options.sensitivity = FMath::Clamp(Run.options.sensitivity, 0, 4);
    }
    SavedOptions = Run.options;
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
    SaveBest();
    Super::EndPlay(Reason);
}
void AScourgeHUD::SaveOptions() {
    if (AutomatedRun || SavedOptions == Run.options)
        return;
    SavedOptions = Run.options;
    GConfig->SetBool(TEXT("Ashgate"), TEXT("AutoCast"), SavedOptions.automatic, GGameUserSettingsIni);
    GConfig->SetBool(TEXT("Ashgate"), TEXT("ReducedMotion"), SavedOptions.reducedMotion,
                     GGameUserSettingsIni);
    GConfig->SetInt(TEXT("Ashgate"), TEXT("Brightness"), SavedOptions.brightness, GGameUserSettingsIni);
    GConfig->SetInt(TEXT("Ashgate"), TEXT("Sensitivity"), SavedOptions.sensitivity, GGameUserSettingsIni);
    GConfig->Flush(false, GGameUserSettingsIni);
}
// Writing the file blocks the game thread, so a run saves once when it stops.
void AScourgeHUD::SaveBest() {
#if !UE_BUILD_SHIPPING
    if (Bench)
        return;
#endif
    if (!BestChanged)
        return;
    BestChanged = false;
    GConfig->SetInt(TEXT("Ashgate"), TEXT("Best"), Best, GGameUserSettingsIni);
    GConfig->Flush(false, GGameUserSettingsIni);
}
void AScourgeHUD::Suspend() {
#if !UE_BUILD_SHIPPING
    if (Bench)
        return;
#endif
    UI.cancel(Run);
    Run.pause();
    SaveBest();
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
    Camera->SetActorLocationAndRotation(
        InWorld({Run.player.x, Run.player.y, ashgate::eye(Run)}),
        FRotator(-3.16 + FMath::RadiansToDegrees(Run.pitch), FMath::RadiansToDegrees(Run.yaw), 0));
    for (int32 I = 0; I < Hosts.Num(); ++I) {
        const auto &E = Run.enemies[I];
        auto *Part = Hosts[I].Get();
        bool Visible = E.alive();
        Part->SetVisibility(Visible);
        if (!Visible)
            continue;
        auto Direction = Run.player - E.position;
        float Yaw = FMath::RadiansToDegrees(std::atan2(Direction.x, Direction.y)) - 90.f;
        bool Hound = E.type == ashgate::Host::Hound;
        float Size = E.type == ashgate::Host::Crown ? 3.85f : Hound ? 1.57f : 2.45f;
        Part->SetWorldTransform(FTransform(FRotator(0, Yaw, 0), InWorld({E.position.x, E.position.y, 0}),
                                           FVector(Size, Size, Hound ? 1.29f : Size)));
        float Attack = FMath::Clamp((E.attack - .85f) / .3f, 0.f, 1.f);
        Part->SetCustomPrimitiveDataVector3f(0,
                                             FVector3f(E.gait, E.hit / .12f, Hound ? -1.f - Attack : Attack));
        Part->SetCustomPrimitiveDataVector3f(4, FVector3f(E.movement, std::sin(Run.time * 3.1f + I), 0));
    }
    {
        CSV_SCOPED_TIMING_STAT(Scourge, Actors);
        ashgate::actors(Geometry, Run, true);
    }
    Submit(*Characters, Geometry, Positions, Colors);
}
void AScourgeHUD::SyncCursor() {
    bool Capture = Run.phase == ashgate::Phase::Running;
    if (!UI.desktop || MouseCaptured == Capture)
        return;
    MouseCaptured = Capture;
    PlayerOwner->SetShowMouseCursor(!Capture);
    if (Capture)
        PlayerOwner->SetInputMode(FInputModeGameOnly().SetConsumeCaptureMouseDown(false));
    else
        PlayerOwner->SetInputMode(
            FInputModeGameAndUI().SetHideCursorDuringCapture(false).SetLockMouseToViewportBehavior(
                EMouseLockMode::DoNotLock));
}
void AScourgeHUD::DesktopInput() {
    using ashgate::Phase;
    auto Pressed = [this](const FKey &Key) { return PlayerOwner->WasInputKeyJustPressed(Key); };
    if (Run.phase == Phase::Running) {
        if (Pressed(EKeys::Escape)) {
            Suspend();
            return;
        }
        auto Down = [this](const FKey &Key) { return PlayerOwner->IsInputKeyDown(Key) ? 1.f : 0.f; };
        Run.move = {Down(EKeys::D) - Down(EKeys::A), Down(EKeys::W) - Down(EKeys::S)};
        float DX, DY;
        PlayerOwner->GetInputMouseDelta(DX, DY);
        Run.look(DX * .024f, DY * .024f);
        Run.firing = PlayerOwner->IsInputKeyDown(EKeys::LeftMouseButton) || Pressed(EKeys::LeftMouseButton);
        if (Pressed(EKeys::SpaceBar) || Pressed(EKeys::RightMouseButton))
            Run.nova();
    } else if (Pressed(EKeys::LeftMouseButton)) {
        // A remote pointing device can deliver a click even when Slate reports no mouse attached.
        auto *Client = GetWorld()->GetGameViewport();
        if (Client && Client->Viewport) {
            FIntPoint Pos;
            Client->Viewport->GetMousePos(Pos);
            UE_LOG(LogTemp, Verbose, TEXT("Menu pointer %d,%d at scale %.2f"), Pos.X, Pos.Y, Scale);
            UI.press(Run, 0, {Pos.X / Scale, Pos.Y / Scale});
        }
    } else if (Run.phase == Phase::Draft || Run.phase == Phase::Ready || Run.phase == Phase::Paused) {
        const FKey Keys[] = {EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four};
        for (int32 Row = 0; Row < 4; ++Row) {
            if (!Pressed(Keys[Row]))
                continue;
            if (Run.phase != Phase::Draft)
                UI.cycleSetting(Run, Row);
            else if (Row < 3)
                Run.choose(Row);
            return;
        }
    }
    if (Run.phase != Phase::Running && Run.phase != Phase::Draft &&
        (Pressed(EKeys::Enter) || (Run.phase == Phase::Paused && Pressed(EKeys::Escape)))) {
        if (Run.phase == Phase::Paused)
            Run.phase = Phase::Running;
        else
            Run.start();
    }
}
#if WITH_EDITOR
// A scripted animation reel. Grant XP to reach the draft on cue, then use
// normal upgrade, movement and casting paths at a reproducible 30 fps.
void AScourgeHUD::CaptureGlove() {
    if (FScreenshotRequest::IsScreenshotRequested())
        return;
    if (InputFrame == 151) {
        bool OK = Run.augments[0] && Run.augments[1] && Run.shots > 0;
        UE_LOG(LogTemp, Display, TEXT("Pyre capture complete: %d casts, level %d"), Run.shots, Run.level);
        FPlatformMisc::RequestExitWithStatus(false, OK ? 0 : 1);
        return;
    }
    if (InputFrame == 1) {
        Run.start();
        Run.yaw = -.45f;
    }
    if (InputFrame == 31 || InputFrame == 100)
        Run.xp = Run.required();
    if (InputFrame == 40 || InputFrame == 109)
        Run.choose(InputFrame == 40 ? 0 : 1);
    Run.firing = (InputFrame >= 79 && InputFrame < 95) || InputFrame >= 144;
    Run.advance(2 * ashgate::Run::step);
    UpdateView();
    FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Pyre%03d.png"), InputFrame++), false, false);
}
// Send events through the player controller so the test exercises Unreal input
// processing, cursor ownership and the same simulation as a normal game.
void AScourgeHUD::TestDesktopInput() {
    using ashgate::Phase;
    auto Send = [this](const FKey &Key, EInputEvent Event = IE_Pressed, float Amount = 1.f) {
        PlayerOwner->InputKey(FInputKeyEventArgs::CreateSimulated(Key, Event, Amount, 1));
    };
    auto Tap = [&](const FKey &Key) {
        Send(Key);
        Send(Key, IE_Released, 0);
    };
    switch (++InputFrame) {
    case 1:
        Tap(EKeys::Enter);
        break;
    case 5:
        Send(EKeys::W);
        Send(EKeys::MouseX, IE_Axis, -23.f);
        Send(EKeys::MouseY, IE_Axis, 16.f);
        DesktopPassed = Run.shots == 0;
        Send(EKeys::LeftMouseButton);
        break;
    case 12:
        Send(EKeys::W, IE_Released, 0);
        Send(EKeys::LeftMouseButton, IE_Released, 0);
        Tap(EKeys::SpaceBar);
        break;
    case 15:
        UE_LOG(LogTemp, Display, TEXT("Desktop move=%.3f turn=%.3f nova=%.3f"), Run.player.y, Run.yaw,
               Run.recharge);
        DesktopPassed &= Run.shots == 1 && Run.pitch != 0 && Run.player.y > -4 && Run.yaw < 0 &&
                         Run.recharge > 0 && MouseCaptured;
        Tap(EKeys::Escape);
        break;
    case 18:
        DesktopPassed &= Run.phase == Phase::Paused && !MouseCaptured;
        Tap(EKeys::Three);
        break;
    case 20:
        DesktopPassed &= Run.options.brightness == 2 && Run.phase == Phase::Paused;
        Tap(EKeys::Enter);
        break;
    case 21:
        DesktopPassed &= Run.phase == Phase::Running && MouseCaptured;
        Run.xp = Run.required();
        break;
    case 28:
        DesktopPassed &= Run.phase == Phase::Draft && !MouseCaptured;
        Tap(EKeys::Two);
        break;
    case 32:
        DesktopPassed &= Run.phase == Phase::Running && Run.interval < .31f && MouseCaptured;
        UE_LOG(LogTemp, Display, TEXT("Desktop smoke %s"), DesktopPassed ? TEXT("passed") : TEXT("failed"));
        FPlatformMisc::RequestExitWithStatus(false, DesktopPassed ? 0 : 1);
        break;
    }
}
#endif
#if !UE_BUILD_SHIPPING
// Plays the run from Tests/RunTests.cpp. Add -benchmark -fps=60 for one fixed step
// per frame, so two builds render the same frames and their captures line up.
void AScourgeHUD::Benchmark() {
    using ashgate::Phase;
    if (Run.phase == Phase::Ready) {
        UE_LOG(LogTemp, Display, TEXT("Bench start %.3f"), FPlatformTime::Seconds() - GStartTime);
        Run.start();
        FCsvProfiler::Get()->OnCSVProfileFinished().AddLambda([](const FString &File) {
            UE_LOG(LogTemp, Display, TEXT("Bench capture %s"), *File);
            FPlatformMisc::RequestExit(false);
        });
        FCsvProfiler::Get()->BeginCapture();
        return;
    }
    if (++BenchFrames == 1)
        UE_LOG(LogTemp, Display, TEXT("Bench first frame %.3f"), FPlatformTime::Seconds() - GStartTime);
    if (Run.phase == Phase::Draft)
        Run.choose(0);
    if (Run.phase != Phase::Running) {
        if (FCsvProfiler::IsCapturing() && !FCsvProfiler::Get()->IsEndCapturePending()) {
            UE_LOG(LogTemp, Display, TEXT("Bench end frames=%d time=%.3f kills=%d phase=%d"), BenchFrames,
                   Run.time, Run.kills, int32(Run.phase));
            FCsvProfiler::Get()->EndCapture();
        }
        return;
    }
    float Nearest = 100;
    for (const auto &E : Run.enemies) {
        auto Delta = E.position - Run.player;
        if (E.alive() && Delta.length() < Nearest) {
            Run.yaw = std::atan2(Delta.x, Delta.y);
            Nearest = Delta.length();
        }
    }
    if (Nearest < 3)
        Run.nova();
    if (FParse::Param(FCommandLine::Get(), TEXT("BenchShots")) && BenchFrames % 240 == 60)
        FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Bench%04d.png"), BenchFrames), true,
                                              false);
}
#endif
void AScourgeHUD::Tick(float DeltaSeconds) {
    Super::Tick(DeltaSeconds);
#if WITH_EDITOR
    if (Characters && AutomatedRun && FParse::Param(FCommandLine::Get(), TEXT("PyreCapture")) &&
        !GetWorld()->IsPlayInEditor()) {
        if (GetWorld()->GetTimeSeconds() > 2)
            CaptureGlove();
        return;
    }
#endif
#if !UE_BUILD_SHIPPING
    if (Bench && Characters)
        Benchmark();
    else
#endif
        if (UI.desktop && Characters) {
        DesktopInput();
        SyncCursor();
    }
#if WITH_EDITOR
    if (UI.desktop && FParse::Param(FCommandLine::Get(), TEXT("DesktopSmoke")) &&
        !GetWorld()->IsPlayInEditor() && GetWorld()->GetTimeSeconds() > 2)
        TestDesktopInput();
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
    SaveOptions();
    if (!Characters || Run.phase != ashgate::Phase::Running)
        return;
#if WITH_EDITOR
    // A repeatable 60 Hz simulation makes art comparisons independent of shader warm-up.
    if (AutomatedRun)
        DeltaSeconds = ashgate::Run::step;
#endif
    Run.advance(DeltaSeconds);
    if (Run.phase != ashgate::Phase::Running) {
        UI.cancel(Run);
#if !UE_BUILD_SHIPPING
        if (!Bench)
#endif
            SyncCursor();
    }
#if WITH_EDITOR
    if (AutomatedRun) {
        UpdateView();
        return;
    }
#endif
    if (Run.kills > Best) {
        Best = Run.kills;
        BestChanged = true;
    }
    if (Run.phase != ashgate::Phase::Running)
        SaveBest();
    UpdateView();
}
void AScourgeHUD::DrawHUD() {
    Super::DrawHUD();
    CSV_SCOPED_TIMING_STAT(Scourge, DrawHUD);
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
