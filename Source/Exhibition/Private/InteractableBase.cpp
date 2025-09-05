#include "InteractableBase.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ExhibitionCharacter.h"
#include "InteractWidgetBase.h"
#include "Components/BillboardComponent.h"
#include "ExhibitionGameInstance.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "UIBase.h"
#include "Kismet/GameplayStatics.h"

void AInteractableBase::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ApplyVisitedVisual(false); // show Unvisited art in-editor
}


float AInteractableBase::GetStationRadius2D() const
{
    if (TriggerBox)
    {
        const FVector Ext = TriggerBox->GetScaledBoxExtent();
        return FMath::Sqrt(Ext.X * Ext.X + Ext.Y * Ext.Y); // 2D circumscribed radius
    }
    // Fallback if no trigger: use actor bounds
    FVector Origin, Extent;
    GetActorBounds(false, Origin, Extent, true);
    return FMath::Sqrt(Extent.X * Extent.X + Extent.Y * Extent.Y);
}

AInteractableBase::AInteractableBase()
{
    PrimaryActorTick.bCanEverTick = false;

    LogoComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("LogoComponent"));
    RootComponent = LogoComponent;

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    TriggerBox->SetupAttachment(RootComponent);
    TriggerBox->SetBoxExtent(FVector(100.f, 100.f, 100.f));
    TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
}

void AInteractableBase::BeginPlay()
{
    Super::BeginPlay();

    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AInteractableBase::OnOverlapBegin);
    TriggerBox->OnComponentEndOverlap.AddDynamic(this, &AInteractableBase::OnOverlapEnd);

    const FName EffectiveId = StationId.IsNone() ? FName(*GetName()) : StationId;

    bool bVisited = false;
    if (auto* GI = GetWorld()->GetGameInstance<UExhibitionGameInstance>())
    {
        bVisited = GI->HasVisited(EffectiveId);
    }

    ApplyVisitedVisual(bVisited); // sets VisitedLogo or UnvisitedLogo
}



void AInteractableBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult)
{
    if (LogoComponent)               // your UBillboardComponent root
    {
        LogoComponent->SetHiddenInGame(true, true);   // HIDE logo while popup is up
    }

    

    ApplyVisitedVisual(true);

    const FName EffectiveId = StationId.IsNone() ? FName(*GetName()) : StationId;

    if (auto* GI = GetWorld()->GetGameInstance<UExhibitionGameInstance>()) {
        GI->MarkVisited(EffectiveId);
        UE_LOG(LogTemp, Log, TEXT("[Visited] %s"), *EffectiveId.ToString()); // quick test signal
    }

    if (FloatingTextWidget)
    {
        FloatingTextWidget->SetVisibility(false);
    }
    if (!PopupWidgetInstance && InteractWidgetClass)
    {
        PopupWidgetInstance = CreateWidget<UInteractWidgetBase>(GetWorld(), InteractWidgetClass);
        if (PopupWidgetInstance)
        {
            // push per-instance config into the widget
            PopupWidgetInstance->QuestionText          = PromptText;
            PopupWidgetInstance->bYesIsCorrect         = bYesIsCorrect;
            PopupWidgetInstance->ResultTextAfterAnswer = ResultTextAfterAnswer;
            PopupWidgetInstance->QRTexture             = QRTexture;

            PopupWidgetInstance->OnAnswered.AddDynamic(this, &AInteractableBase::HandleAnswered);
            PopupWidgetInstance->OnPopupClosed.AddDynamic(this, &AInteractableBase::HandlePopupClosed);

            PopupWidgetInstance->AddToViewport();
            SetGlobalHUDVisibility(false);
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
    if (LogoComponent)
    {
        LogoComponent->SetHiddenInGame(false, true);  // SHOW logo again when leaving
    }

    if (FloatingTextWidget)
    {
        FloatingTextWidget->SetVisibility(true);
    }
    if (PopupWidgetInstance)
    {
        PopupWidgetInstance->RemoveFromParent();
        PopupWidgetInstance = nullptr;
    }
    SetGlobalHUDVisibility(true);

    
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    // Tablet-style input in editor (mouse behaves like touch, no cursor)
    PC->bEnableTouchEvents = true;
    PC->bEnableClickEvents = true;
    PC->bShowMouseCursor   = false;

}
void AInteractableBase::ApplyVisitedVisual(bool bVisited)
{
    if (!LogoComponent) return;

    if (bVisited && VisitedLogo)
    {
        LogoComponent->SetSprite(VisitedLogo);
    }
    else if (UnvisitedLogo)
    {
        LogoComponent->SetSprite(UnvisitedLogo);
    }
}
// cpp
void AInteractableBase::HandleAnswered(bool bCorrect)
{
    const FName Id = StationId.IsNone() ? FName(*GetName()) : StationId;
    if (auto* GI = GetWorld()->GetGameInstance<UExhibitionGameInstance>())
        GI->MarkAnswered(Id, bCorrect);
}
void AInteractableBase::SetGlobalHUDVisibility(bool bVisible)
{
    if (!GetWorld()) return;
    TArray<UUserWidget*> Found;
    UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), Found, UUIBase::StaticClass(), false);
    for (UUserWidget* W : Found)
    {
        W->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    }
}

void AInteractableBase::HandlePopupClosed()
{
    SetGlobalHUDVisibility(true);                 // show HUD back
    if (LogoComponent) LogoComponent->SetHiddenInGame(false, true);
    PopupWidgetInstance = nullptr;
}