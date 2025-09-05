#include "UIBase.h"
#include "Components/Button.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "ExhibitionGameInstance.h"
#include "InteractableBase.h"

void UUIBase::NativeConstruct()
{
	Super::NativeConstruct();

	if (ResetButton)
	{
		ResetButton->OnClicked.AddDynamic(this, &UUIBase::OnResetClicked);
	}
	if (auto* GI = Cast<UExhibitionGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		GI->OnSessionStatsChanged.AddDynamic(this, &UUIBase::RefreshStats);
	}
	RefreshStats();
}

void UUIBase::OnResetClicked()
{
	// Only reset session state/visuals — no repositioning
	ResetSession();
}

void UUIBase::ResetSession()
{
	if (auto* GI = Cast<UExhibitionGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		GI->ResetVisited();
	}

	// Immediately refresh all station visuals
	if (UWorld* World = GetWorld())
	{
		for (TActorIterator<AInteractableBase> It(World); It; ++It)
		{
			It->ApplyVisitedVisual(false);
		}
	}
}

// UUIBase.cpp
#define LOCTEXT_NAMESPACE "UIBase"

void UUIBase::RefreshStats()
{
	if (auto* GI = Cast<UExhibitionGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		const int32 Remaining = GI->GetRemainingCount();
		const int32 Correct   = GI->GetCorrectCount();

		if (RemainingText)
		{
			RemainingText->SetText(
				FText::Format(LOCTEXT("RemainingFmt", "Left to visit: {0}"),
							  FText::AsNumber(Remaining)));
		}
		if (CorrectText)
		{
			CorrectText->SetText(
				FText::Format(LOCTEXT("CorrectFmt", "Correctly answered: {0}"),
							  FText::AsNumber(Correct)));
		}
	}
}

#undef LOCTEXT_NAMESPACE
