// Copyright Epic Games, Inc. All Rights Reserved.

#include "ExhibitionGameMode.h"
#include "EngineUtils.h"
#include "ExhibitionCharacter.h"
#include "ExhibitionGameInstance.h"
#include "InteractableBase.h"
#include "UIBase.h"
#include "Blueprint/UserWidget.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AExhibitionGameMode::AExhibitionGameMode()
{
    // set default pawn class to our Blueprinted character
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
    if (PlayerPawnBPClass.Class != nullptr)
    {
        DefaultPawnClass = PlayerPawnBPClass.Class;
    }
}

void AExhibitionGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
    Super::HandleStartingNewPlayer_Implementation(NewPlayer);

    APlayerController* PC = Cast<APlayerController>(NewPlayer);
    if (!PC || !PC->IsLocalController()) return;

    // Tablet-style input in editor (mouse behaves like touch, no cursor)
    PC->bEnableTouchEvents = true;
    PC->bEnableClickEvents = true;
    PC->bShowMouseCursor   = false;

    // Count stations and publish to GI (for HUD counters)
    int32 Count = 0;
    for (TActorIterator<AInteractableBase> It(GetWorld()); It; ++It) { ++Count; }
    if (auto* GI = Cast<UExhibitionGameInstance>(UGameplayStatics::GetGameInstance(this)))
    {
        GI->SetTotalStations(Count);
    }

    // Spawn HUD
    if (UIBaseClass)
    {
        if (UUIBase* UI = CreateWidget<UUIBase>(PC, UIBaseClass))
        {
            UI->AddToViewport(100);
        }
    }

#if WITH_EDITOR
    // Optional: sanity-check that PlayerStart/pawn isn’t overlapping a station at map placement
    if (APawn* Pawn = PC->GetPawn())
    {
        const UCapsuleComponent* Cap = Pawn->FindComponentByClass<UCapsuleComponent>();
        const float PawnR = Cap ? Cap->GetScaledCapsuleRadius() : 40.f;
        const FVector2D P2D(Pawn->GetActorLocation().X, Pawn->GetActorLocation().Y);

        float MinClear = FLT_MAX;
        const AInteractableBase* Nearest = nullptr;

        for (TActorIterator<AInteractableBase> It(GetWorld()); It; ++It)
        {
            const AInteractableBase* S = *It;
            const float R = S->GetStationRadius2D(); // your TriggerBox-based radius
            const FVector2D S2D(S->GetActorLocation().X, S->GetActorLocation().Y);
            const float EdgeClear = FVector2D::Distance(P2D, S2D) - (PawnR + R);
            if (EdgeClear < MinClear) { MinClear = EdgeClear; Nearest = S; }
        }

        if (MinClear < 0.f)
        {
            UE_LOG(LogTemp, Error, TEXT("PlayerStart overlaps station '%s' by %.1f uu. Nudge either in the editor."),
                   *GetNameSafe(Nearest), -MinClear);
        }
        else
        {
            UE_LOG(LogTemp, Log, TEXT("Spawn clearance OK: %.1f uu to nearest station."), MinClear);
        }
    }
#endif
}
