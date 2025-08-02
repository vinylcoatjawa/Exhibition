#include "InteractWidgetBase.h"
#include "Kismet/GameplayStatics.h"
#include "ExhibitionCharacter.h"
#include "GameFramework/PlayerController.h"
#include "Components/Button.h"



void UInteractWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();

	if (YesButton)
	{
		YesButton->OnClicked.AddDynamic(this, &UInteractWidgetBase::OnYesButtonClicked);
	}

	if (NoButton)
	{
		NoButton->OnClicked.AddDynamic(this, &UInteractWidgetBase::OnNoButtonClicked);
	}
}


void UInteractWidgetBase::OnYesButtonClicked()
{
	RemoveFromParent();
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (PC)
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
	}
	AExhibitionCharacter* MyChar = Cast<AExhibitionCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (MyChar)
	{
		MyChar->StartCameraLerpBackToGameplay();
	}
}

void UInteractWidgetBase::OnNoButtonClicked()
{
	OnYesButtonClicked();
}
