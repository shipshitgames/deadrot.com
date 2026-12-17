#include "Scourge.h"
#include "UnrealClient.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "InputKeyEventArgs.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/InputComponent.h"
#include "Engine/Canvas.h"
#include "Engine/GameViewportClient.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "MediaPlayer.h"
#include "MediaTexture.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/App.h"
#include "Misc/CoreDelegates.h"
#include "ProceduralMeshComponent.h"
#include "ProfilingDebugging/CsvProfiler.h"
#include "Sound/SoundWave.h"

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
        // The gallery can see below the horizon through the outer gantries.
        ashgate::Vertex P{{A.x, A.y, -32}, Fire}, Q{{B.x, B.y, -32}, Fire};
        ashgate::Vertex R{{B.x, B.y, 31}, Dusk}, S{{A.x, A.y, 31}, Dusk};
        ashgate::Vertex Zenith{{0, 0, 42}, Dusk};
        Mesh.insert(Mesh.end(), {P, Q, R, P, R, S, S, R, Zenith});
    }
}
FColor Pigment(const ashgate::Vertex &V) {
    auto C = V.color;
    FColor Color = FLinearColor(C.x, C.y, C.z).ToFColor(false);
    Color.A = static_cast<uint8>(V.finish);
    return Color;
}
// A new vertex count recreates the section and its render proxy. Spare vertices
// collapse onto one point, so hosts and effects can come and go within a section.
void Submit(UProceduralMeshComponent &Component, const ashgate::Mesh &Mesh, TArray<FVector> &Positions,
            TArray<FColor> &Colors, int32 MinimumBuckets = 0) {
    CSV_SCOPED_TIMING_STAT(Scourge, Submit);
    constexpr int32 Bucket = 1536; // whole triangles
    const int32 Used = FMath::Max(static_cast<int32>(Mesh.size()), MinimumBuckets * Bucket);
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
    auto *Gun = LoadObject<UStaticMesh>(
        nullptr, TEXT("/Game/Pyre/pyre-cannon/StaticMeshes/pyre-cannon.pyre-cannon"));
    if (!Gun)
        UE_LOG(LogTemp, Fatal, TEXT("Rebuild the Pyre cannon with Tools/unreal.sh editor"));
    Cannon = NewObject<UStaticMeshComponent>(this);
    Cannon->SetStaticMesh(Gun);
    Cannon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Cannon->SetCastShadow(false);
    Cannon->RegisterComponent();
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
                   FParse::Param(FCommandLine::Get(), TEXT("PyreCapture")) ||
                   FParse::Param(FCommandLine::Get(), TEXT("AshgateCapture")) ||
                   FParse::Param(FCommandLine::Get(), TEXT("DoomReel"));
    if (FParse::Param(FCommandLine::Get(), TEXT("AshgateCapture")) ||
        FParse::Param(FCommandLine::Get(), TEXT("DoomReel")))
        UI.desktop = !FParse::Param(FCommandLine::Get(), TEXT("TouchHUD"));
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
        GConfig->GetInt(TEXT("Ashgate"), TEXT("Fighter"), Run.options.fighter, GGameUserSettingsIni);
        Run.options.fighter = FMath::Clamp(Run.options.fighter, 0, int32(ashgate::roster.size()) - 1);
        Run.options.brightness = FMath::Clamp(Run.options.brightness, 0, 2);
        Run.options.sensitivity = FMath::Clamp(Run.options.sensitivity, 0, 4);
    }
    SavedOptions = Run.options;
    for (const TCHAR *Name : {TEXT("ASHGATE"), TEXT("RANGER"), TEXT("BULWARK"), TEXT("VECTOR"), TEXT("PATCH"), TEXT("LOGO")}) {
        auto *Art = LoadObject<UTexture2D>(nullptr, *FString::Printf(TEXT("/Game/UI/%s.%s"), Name, Name));
        if (!Art)
            UE_LOG(LogTemp, Fatal, TEXT("Import the title art with Tools/unreal.sh editor"));
        TitleArt.Add(Name, Art);
    }
    for (const TCHAR *Name : {TEXT("MUSIC_COMBAT"), TEXT("MUSIC_BOSS"), TEXT("SFX_SHOT"), TEXT("SFX_NOVA"),
                              TEXT("SFX_HIT"), TEXT("SFX_DASH"), TEXT("SFX_KILL")}) {
        if (auto *Wave =
                LoadObject<USoundWave>(nullptr, *FString::Printf(TEXT("/Game/Audio/%s.%s"), Name, Name)))
            Sounds.Add(Name, Wave);
        else
            UE_LOG(LogTemp, Warning, TEXT("Missing audio asset /Game/Audio/%s"), Name);
    }
    UpdateAudio();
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
    if (TitlePlayer)
        TitlePlayer->Close();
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
    GConfig->SetInt(TEXT("Ashgate"), TEXT("Fighter"), SavedOptions.fighter, GGameUserSettingsIni);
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
void AScourgeHUD::UpdateAudio() {
    auto PlaySfx = [this](const TCHAR *Key, float Volume, float PitchMin, float PitchMax) {
        if (auto *Found = Sounds.Find(Key); Found && *Found)
            UGameplayStatics::PlaySound2D(this, Found->Get(), Volume, FMath::FRandRange(PitchMin, PitchMax));
    };
    if (Run.sfxShot)
        PlaySfx(TEXT("SFX_SHOT"), .58f, .92f, 1.08f);
    if (Run.sfxHit)
        PlaySfx(TEXT("SFX_HIT"), .38f, 1.05f, 1.25f);
    if (Run.sfxKill)
        PlaySfx(TEXT("SFX_KILL"), .65f, .90f, 1.12f);
    if (Run.sfxNova)
        PlaySfx(TEXT("SFX_NOVA"), .85f, .95f, 1.05f);
    if (Run.sfxDash)
        PlaySfx(TEXT("SFX_DASH"), .52f, 1.25f, 1.45f);
    if (Run.sfxHurt)
        PlaySfx(TEXT("SFX_NOVA"), .45f, .55f, .68f);
    if (Run.sfxUpgrade)
        PlaySfx(TEXT("SFX_KILL"), .55f, 1.35f, 1.45f);
    Run.clearAudio();

    const int32 DesiredTrack = (Run.phase == ashgate::Phase::Running && Run.wave == 3) ? 1 : 0;
    const float TargetVol = (Run.phase == ashgate::Phase::Running) ? (DesiredTrack ? .65f : .52f) : .20f;
    if (DesiredTrack != ActiveTrack || !IsValid(MusicPlayer)) {
        const TCHAR *TrackKey = DesiredTrack ? TEXT("MUSIC_BOSS") : TEXT("MUSIC_COMBAT");
        if (auto *Found = Sounds.Find(TrackKey); Found && *Found) {
            if (IsValid(MusicPlayer))
                MusicPlayer->Stop();
            MusicPlayer = UGameplayStatics::SpawnSound2D(this, Found->Get(), TargetVol, 1.f, 0.f, nullptr,
                                                         false, false);
            ActiveTrack = DesiredTrack;
        }
    } else if (IsValid(MusicPlayer)) {
        MusicPlayer->SetVolumeMultiplier(TargetVol);
    }
}
void AScourgeHUD::UpdateView() {
    float ShakeAmt = Run.options.reducedMotion ? 0.f : Run.shake;
    float ShakeX = ShakeAmt * FMath::Sin(Run.time * 57.f) * .045f;
    float ShakeZ = ShakeAmt * FMath::Cos(Run.time * 73.f) * .035f;
    float PitchKick = Run.options.reducedMotion ? 0.f : Run.recoil;
    Camera->SetActorLocationAndRotation(
        InWorld({Run.player.x + ShakeX, Run.player.y, ashgate::eye(Run) + ShakeZ}),
        FRotator(-3.16 + FMath::RadiansToDegrees(Run.pitch + PitchKick), FMath::RadiansToDegrees(Run.yaw), 0));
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
        float Height = Hound ? 1.29f : Size;
        Part->SetWorldTransform(FTransform(FRotator(0, Yaw, 0), InWorld({E.position.x, E.position.y, E.feet}),
                                           FVector(Size, Size, Height)));
        // Project the animated toes onto the incline in the sculpt's local centimetres.
        FVector3f Plane(0, 0, E.feet * 100 / Height);
        if (auto *Ramp = ashgate::footRamp(E)) {
            constexpr auto &Map = ashgate::maps::foundryMap;
            auto Facing = Direction.unit();
            float Grade = Map.deck() / (Ramp->top - Ramp->bottom) * Size / Height;
            Plane = FVector3f(Facing.x * Grade, Facing.y * Grade,
                              Map.slope(*Ramp, E.position.y) * 100 / Height);
        }
        Part->SetCustomPrimitiveDataVector3f(8, Plane);
        Part->SetCustomPrimitiveDataVector3f(
            12, FVector3f(E.feet, ashgate::maps::foundryMap.deck(), 0) * (100 / Height));
        float Attack = FMath::Clamp((E.attack - .85f) / .3f, 0.f, 1.f);
        Part->SetCustomPrimitiveDataVector3f(0,
                                             FVector3f(E.gait, E.hit / .12f, Hound ? -1.f - Attack : Attack));
        Part->SetCustomPrimitiveDataVector3f(4, FVector3f(E.movement, std::sin(Run.time * 3.1f + I),
                                                       E.rush ? 1.f : 0.f));
    }
    {
        CSV_SCOPED_TIMING_STAT(Scourge, Actors);
        ashgate::CannonPose Pose;
        ashgate::actors(Geometry, Run, true, &Pose);
        // Blender +Y becomes -Y in Unreal's glTF importer.
        auto Basis = FRotationMatrix::MakeFromYZ(-InWorld(Pose.axis), InWorld(Pose.top));
        Cannon->SetWorldTransform(FTransform(Basis.ToQuat(), InWorld(Pose.origin), FVector(Pose.scale)));
        Cannon->SetCustomPrimitiveDataVector3f(0, FVector3f(Run.augments[0], Run.augments[1], Run.augments[2]));
        Cannon->SetCustomPrimitiveDataVector3f(4, FVector3f(Pose.left, Pose.right, Pose.left + Pose.right));
    }
    // The scripted upgrade peaks at 10,116 vertices. Keep seven buckets
    // (10,752) through the quiet frames so each cast reuses the same section.
    Submit(*Characters, Geometry, Positions, Colors, 7);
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
        if (Pressed(EKeys::LeftShift))
            Run.dash();
    } else if (Pressed(EKeys::LeftMouseButton)) {
        // A remote pointing device can deliver a click even when Slate reports no mouse attached.
        auto *Client = GetWorld()->GetGameViewport();
        if (Client && Client->Viewport) {
            FIntPoint Pos;
            Client->Viewport->GetMousePos(Pos);
            UE_LOG(LogTemp, Verbose, TEXT("Menu pointer %d,%d at scale %.2f"), Pos.X, Pos.Y, Scale);
            UI.press(Run, 0, {Pos.X / Scale, Pos.Y / Scale});
        }
    } else {
        const FKey Keys[] = {EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four};
        for (int32 Row = 0; Row < 4; ++Row) {
            if (!Pressed(Keys[Row]))
                continue;
            if (Run.phase == Phase::Draft)
                Run.choose(Row);
            else if (Run.phase == Phase::Paused || (Run.phase == Phase::Ready && UI.settings))
                UI.cycleSetting(Run, Row);
            else
                Run.options.fighter = Row;
            return;
        }
    }
    if (Run.phase != Phase::Running && Run.phase != Phase::Draft &&
        (Pressed(EKeys::Enter) || (Run.phase == Phase::Paused && Pressed(EKeys::Escape))))
        UI.start(Run);
}
#if WITH_EDITOR
// Sample a gallery hold at fixed ticks, then frame each approach.
// Enemy routes, warnings and hit reactions use the ordinary simulation.
void AScourgeHUD::CaptureMap() {
    if (FScreenshotRequest::IsScreenshotRequested())
        return;
    constexpr auto &Map = ashgate::maps::foundryMap;
    constexpr auto West = Map.ramps[0], East = Map.ramps[1];
    constexpr float Deck = Map.deck(), South = UE_PI;
    constexpr ashgate::Vec Hold{0, (Map.gallery.box.bottom + Map.gallery.box.top) * .5f};
    enum class Action { HoldStill, Drop, Nova, Cast };
    struct Shot {
        const TCHAR *Name;
        int32 Steps;
        ashgate::Vec Eye;
        float Feet, Yaw, Pitch;
        Action Input = Action::HoldStill;
    };
    const Shot Shots[] = {
        {TEXT("Loop"), 150, Map.start, 0, 0, .06f},
        {TEXT("Underpass"), 270, {0, 2.45f}, 0, .04f, .03f},
        {TEXT("WestRamp"), 360, West.south() - ashgate::Vec{.65f, 3.2f}, 0, .12f, .08f},
        {TEXT("EastRamp"), 150, East.south() - ashgate::Vec{-.5f, 3.5f}, 0, -.09f, .13f},
        {TEXT("Drop"), 285, {0, Map.gallery.box.top - .33f}, Deck, South, -.77f},
        {TEXT("Falling"), 474, Hold, Deck, South, -.22f, Action::Drop},
        {TEXT("Nova"), 490, Hold, Deck, South, -.36f, Action::Nova},
        {TEXT("Impact"), 655, {East.south().x, Hold.y}, Deck, South, -.31f, Action::Cast},
        {TEXT("LowerPack"), 567, Hold, Deck, South, -.35f},
        {TEXT("WestWarning"), 390, {West.south().x, Hold.y}, Deck, -2.55f, -.16f},
        {TEXT("Pincer"), 710, {0, Map.gallery.box.bottom + .42f}, Deck, South, -.29f},
        {TEXT("EastWarning"), 732, {East.right - .4f, Hold.y}, Deck, 2.63f, -.19f},
        {TEXT("WestPack"), 655, {West.right - .35f, Map.gallery.box.bottom + .22f}, Deck, -2.78f, -.47f},
        {TEXT("EastPack"), 655, {East.south().x, Map.gallery.box.top - .43f}, Deck, South, -.44f},
        {TEXT("Crest"), 747, {-2.15f, Hold.y}, Deck, -UE_HALF_PI, -.18f},
        {TEXT("Contact"), 140, {Map.cover[0].box.right + .3f, 1.65f}, 0, -.65f, -.15f},
        {TEXT("Landing"), 631, {East.right + 1.6f, East.bottom - .4f}, 0, -.62f, .05f},
        {TEXT("Rail"), 188, {2.3f, Map.gallery.box.bottom + .3f}, Deck, 2.68f, -.94f},
    };
    // Allow the camera and texture streaming to settle between cuts.
    // A cold shader launch can use up the time delay on the first frame.
    const int32 Frame = InputFrame++ - 60;
    if (Frame < 0)
        return;
    constexpr int32 Settle = 6;
    const int32 Index = Frame / Settle;
    if (Index == UE_ARRAY_COUNT(Shots)) {
        UE_LOG(LogTemp, Display, TEXT("Ashgate map capture complete: %d frames"), Index);
        FPlatformMisc::RequestExit(false);
        return;
    }
    const auto &View = Shots[Index];
    if (Frame % Settle == 0) {
        Run.options.automatic = false;
        Run.options.reducedMotion = !UI.desktop;
        Run.start();
        Run.player = Hold;
        Run.feet = Deck;
        for (int32 I = 0; I < View.Steps; ++I)
            Run.advance(ashgate::Run::step);
        Run.player = View.Eye;
        Run.feet = View.Feet;
        Run.yaw = View.Yaw;
        Run.pitch = View.Pitch;
        if (View.Input == Action::Drop) {
            Run.move = {0, 1};
            for (int32 I = 0; I < 33; ++I)
                Run.advance(ashgate::Run::step);
        } else if (View.Input == Action::Nova) {
            Run.nova();
            Run.advance(.2f);
        } else if (View.Input == Action::Cast) {
            Run.firing = true;
            Run.advance(ashgate::Run::step);
        }
    }
    UpdateView();
    if (Frame % Settle == Settle - 1)
        FScreenshotRequest::RequestScreenshot(
            FString::Printf(TEXT("Ashgate%s-%s.png"), UI.desktop ? TEXT("Mac") : TEXT("Phone"), View.Name),
            false, false);
}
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
// Automated 12-second 30fps DOOM gameplay reel (title -> high-speed combat, dash, scatter-cannon, Nova).
void AScourgeHUD::CaptureReel() {
    if (FScreenshotRequest::IsScreenshotRequested())
        return;
    constexpr int32 TotalFrames = 360;
    if (InputFrame >= TotalFrames) {
        UE_LOG(LogTemp, Display, TEXT("DoomReel complete: %d frames, kills=%d"), InputFrame, Run.kills);
        FPlatformMisc::RequestExitWithStatus(false, 0);
        return;
    }
    if (InputFrame == 0) {
        Run.options.automatic = true;
        Run.options.reducedMotion = false;
        Run.phase = ashgate::Phase::Ready;
    } else if (InputFrame == 36) {
        Run.start();
    } else if (InputFrame > 36) {
        if (Run.phase == ashgate::Phase::Draft)
            Run.choose(InputFrame % 2);
        if (Run.phase == ashgate::Phase::Running) {
            // Track nearest visible threat smoothly while orbiting the open central arena
            float Nearest = 100.f;
            ashgate::Vec AimDir = Run.facing();
            for (const auto &E : Run.enemies) {
                if (!E.alive())
                    continue;
                auto D = E.position - Run.player;
                if (D.length() < Nearest) {
                    Nearest = D.length();
                    AimDir = D.unit();
                }
            }
            float TargetYaw = std::atan2(AimDir.x, AimDir.y);
            float Diff = TargetYaw - Run.yaw;
            while (Diff > UE_PI)
                Diff -= UE_TWO_PI;
            while (Diff < -UE_PI)
                Diff += UE_TWO_PI;
            Run.yaw += FMath::Clamp(Diff, -.24f, .24f);
            Run.pitch = FMath::Lerp(Run.pitch, -.04f, .15f);
            // Orbit around center {0, -3.5} so the bot stays in open sightlines and never hugs a wall
            ashgate::Vec Anchor{0.f, -3.5f};
            ashgate::Vec ToCenter = Anchor - Run.player;
            float OrbitSign = (InputFrame / 75) % 2 ? 1.f : -1.f;
            ashgate::Vec WishWorld =
                (ToCenter.length() > 3.2f ? ToCenter.unit() * .9f : ashgate::Vec{}) +
                AimDir.right() * (OrbitSign * .85f) + AimDir * (Nearest > 6.f ? .45f : -.25f);
            Run.move = {WishWorld.dot(Run.facing().right()), WishWorld.dot(Run.facing())};
            if (InputFrame == 85 || InputFrame == 170 || InputFrame == 255)
                Run.dash();
            if (Nearest < 5.0f || InputFrame == 130 || InputFrame == 240)
                Run.nova();
            Run.advance(2 * ashgate::Run::step);
        }
    }
    UpdateView();
    FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("DoomReel%03d.png"), InputFrame++), true, false);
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
    if (Characters && AutomatedRun && FParse::Param(FCommandLine::Get(), TEXT("AshgateCapture")) &&
        !GetWorld()->IsPlayInEditor()) {
        if (GetWorld()->GetTimeSeconds() > 2)
            CaptureMap();
        return;
    }
    if (Characters && AutomatedRun && FParse::Param(FCommandLine::Get(), TEXT("PyreCapture")) &&
        !GetWorld()->IsPlayInEditor()) {
        if (GetWorld()->GetTimeSeconds() > 2)
            CaptureGlove();
        return;
    }
    if (Characters && AutomatedRun && FParse::Param(FCommandLine::Get(), TEXT("DoomReel")) &&
        !GetWorld()->IsPlayInEditor()) {
        if (GetWorld()->GetTimeSeconds() > 1.5f)
            CaptureReel();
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
    UpdateAudio();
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
    UpdateAudio();
    UpdateView();
}
void AScourgeHUD::DrawTitleBackground() {
    const bool Ready = Run.phase == ashgate::Phase::Ready;
    if (!Ready || Run.options.reducedMotion) {
        if (TitlePlayer) {
            TitlePlayer->Close();
            TitleTexture = nullptr;
            TitlePlayer = nullptr;
        }
        if (!Ready)
            return;
    } else if (!TitlePlayer) {
        TitlePlayer = NewObject<UMediaPlayer>(this);
        TitlePlayer->PlayOnOpen = true;
        TitlePlayer->SetLooping(true);
        TitleTexture = NewObject<UMediaTexture>(this);
        TitleTexture->SetMediaPlayer(TitlePlayer);
        TitleTexture->UpdateResource();
        TitlePlayer->OpenFile(FPaths::ConvertRelativePathToFull(FPaths::ProjectContentDir() / TEXT("Movies/ashgate.mp4")));
    }
    UTexture *Frame = TitleArt[TEXT("ASHGATE")];
    if (TitlePlayer && TitlePlayer->IsPlaying() && TitleTexture->GetWidth() > 2)
        Frame = TitleTexture;
    const float W = Canvas->SizeX, H = Canvas->SizeY;
    const float Fit = FMath::Max(W / 1364.f, H / 768.f);
    const float U = W / (1364 * Fit), V = H / (768 * Fit);
    DrawTexture(Frame, 0, 0, W, H, (1-U)*.5f, (1-V)*.28f, U, V, FLinearColor::White, BLEND_Opaque);
}

void AScourgeHUD::DrawHUD() {
    Super::DrawHUD();
    CSV_SCOPED_TIMING_STAT(Scourge, DrawHUD);
    if (!Canvas || !Camera || !Canvas->SizeY)
        return;
    DrawTitleBackground();
    Scale = Canvas->SizeY / 390.f;
    UI.width = Canvas->SizeX / Scale;
    UI.inset = UI.width > 770 ? 60 : 24;
    float BaseFov = 2 * FMath::RadiansToDegrees(FMath::Atan(UI.width / (390 * 1.72f)));
    float DashBoost = (!Run.options.reducedMotion && Run.dashTimer > 0) ? (Run.dashTimer / .15f) * 11.f : 0.f;
    Camera->GetCameraComponent()->SetFieldOfView(BaseFov + DashBoost);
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
        case ashgate::Element::Arc: {
            const int32 Steps = FMath::Max(2, FMath::CeilToInt(48.f * I.fill));
            const float StartAngle = -UE_HALF_PI;
            const float Sweep = UE_TWO_PI * I.fill;
            FVector2D Last(X + W * FMath::Cos(StartAngle), Y + W * FMath::Sin(StartAngle));
            for (int32 N = 1; N <= Steps; ++N) {
                float Angle = StartAngle + Sweep * (float(N) / Steps);
                FVector2D Next(X + W * FMath::Cos(Angle), Y + W * FMath::Sin(Angle));
                DrawLine(Last.X, Last.Y, Next.X, Next.Y, Color, H);
                Last = Next;
            }
            break;
        }
        case ashgate::Element::Image:
            DrawTexture(TitleArt[UTF8_TO_TCHAR(I.text.c_str())], X, Y, W, H, 0, 0, 1, 1, Color);
            break;
        case ashgate::Element::Line:
            DrawLine(X, Y, W, H, Color, 2 * Scale);
            break;
        }
    }
}
