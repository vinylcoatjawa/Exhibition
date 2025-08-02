#include "InteractableBase.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ExhibitionCharacter.h"

AInteractableBase::AInteractableBase()
{
    PrimaryActorTick.bCanEverTick = false;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    TriggerBox->SetupAttachment(RootComponent);
    TriggerBox->SetBoxExtent(FVector(100.f, 100.f, 100.f));
    TriggerBox->SetCollisionProfileName(TEXT("Trigger"));

    FloatingTextWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("FloatingTextWidget"));
    FloatingTextWidget->SetupAttachment(RootComponent);
    FloatingTextWidget->SetWidgetSpace(EWidgetSpace::Screen);
    FloatingTextWidget->SetDrawSize(FVector2D(150, 50));
}

void AInteractableBase::BeginPlay()
{
    Super::BeginPlay();
    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AInteractableBase::OnOverlapBegin);
    TriggerBox->OnComponentEndOverlap.AddDynamic(this, &AInteractableBase::OnOverlapEnd);
}

void AInteractableBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult)
{
    if (FloatingTextWidget)
    {
        FloatingTextWidget->SetVisibility(false);
    }
    if (!PopupWidgetInstance && InteractWidgetClass)
    {
        PopupWidgetInstance = CreateWidget<UUserWidget>(GetWorld(), InteractWidgetClass);
        if (PopupWidgetInstance)
        {
            PopupWidgetInstance->AddToViewport();
        }
    }
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    AExhibitionCharacter* PlayerCharacter = Cast<AExhibitionCharacter>(OtherActor);

    if (PC && PlayerCharacter)
    {
        PlayerCharacter->DisableInput(PC);
        PlayerCharacter->GetCharacterMovement()->StopMovementImmediately();
    }
    if (PC && PopupWidgetInstance)
    {
        PC->bShowMouseCursor = true;
        FInputModeUIOnly InputMode;
        InputMode.SetWidgetToFocus(PopupWidgetInstance->TakeWidget());
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PC->SetInputMode(InputMode);
    }
    if (PlayerCharacter)
    {
        PlayerCharacter->StartCameraLerpToPopup();
    }
}

void AInteractableBase::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (FloatingTextWidget)
    {
        FloatingTextWidget->SetVisibility(true);
    }
    if (PopupWidgetInstance)
    {
        PopupWidgetInstance->RemoveFromParent();
        PopupWidgetInstance = nullptr;
    }
}
