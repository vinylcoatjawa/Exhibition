#include "InteractWidgetBase.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/Border.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "ExhibitionCharacter.h"



static FLinearColor CorrectColor(0.10f, 0.50f, 0.10f, 0.7f);   // dark green
static FLinearColor WrongColor  (0.50f, 0.10f, 0.10f, 0.7f);   // dark red
static FLinearColor NeutralBG   (0.08f, 0.08f, 0.08f, 0.7f);  // neutral

void UInteractWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();

	if (Button_Serious) Button_Serious->OnClicked.AddDynamic(this, &UInteractWidgetBase::OnButton_SeriousClicked);
	if (Button_Satire)  Button_Satire->OnClicked.AddDynamic(this, &UInteractWidgetBase::OnButton_SatireClicked);
	if (Button_Quit)Button_Quit->OnClicked.AddDynamic(this, &UInteractWidgetBase::OnButton_QuitClicked);

	// Initial fill
	if (Text_Prompt) Text_Prompt->SetText(QuestionText);
	ShowQuestionScreen();
}
void UInteractWidgetBase::NativeDestruct()
{
	OnPopupClosed.Broadcast();    
	Super::NativeDestruct();
}

void UInteractWidgetBase::ShowQuestionScreen()
{
	if (Border_Background) Border_Background->SetBrushColor(NeutralBG);

	// Question bits visible
	if (Text_Prompt) Text_Prompt->SetVisibility(ESlateVisibility::Visible);
	if (Button_Serious)  Button_Serious->SetVisibility(ESlateVisibility::Visible);
	if (Button_Satire)   Button_Satire->SetVisibility(ESlateVisibility::Visible);

	// Result bits hidden
	if (Text_result) Text_result->SetVisibility(ESlateVisibility::Hidden);
	if (Image_QR)    Image_QR->SetVisibility(ESlateVisibility::Hidden);
	if (Button_Quit) Button_Quit->SetVisibility(ESlateVisibility::Hidden);
}

void UInteractWidgetBase::ShowResultScreen(bool bCorrect)
{
	if (Border_Background) Border_Background->SetBrushColor(bCorrect ? CorrectColor : WrongColor);

	// Hide question widgets
	if (Text_Prompt) Text_Prompt->SetVisibility(ESlateVisibility::Collapsed);
	if (Button_Serious)  Button_Serious->SetVisibility(ESlateVisibility::Collapsed);
	if (Button_Satire)   Button_Satire->SetVisibility(ESlateVisibility::Collapsed);

	// Show result widgets
	if (Text_result)
	{
		Text_result->SetVisibility(ESlateVisibility::Visible);
		Text_result->SetText(ResultTextAfterAnswer);
	}
	if (Image_QR)
	{
		Image_QR->SetVisibility(ESlateVisibility::Visible);
		if (QRTexture) { Image_QR->SetBrushFromTexture(QRTexture, true); }
	}
	if (Button_Quit) Button_Quit->SetVisibility(ESlateVisibility::Visible);
}


void UInteractWidgetBase::OnButton_SeriousClicked()
{
	const bool bCorrect = bYesIsCorrect;
	ShowResultScreen(bCorrect);
	OnAnswered.Broadcast(bCorrect);
}

void UInteractWidgetBase::OnButton_SatireClicked()
{
	const bool bCorrect = !bYesIsCorrect;
	ShowResultScreen(bCorrect);
	OnAnswered.Broadcast(bCorrect);
}

void UInteractWidgetBase::OnButton_QuitClicked()
{
	// Existing “close + restore input” logic you already had:
	RemoveFromParent();

	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
	}
	if (AExhibitionCharacter* MyChar = Cast<AExhibitionCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
	{
		MyChar->StartCameraLerpBackToGameplay();
	}
}
