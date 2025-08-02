#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InteractWidgetBase.generated.h"

UCLASS()
class EXHIBITION_API UInteractWidgetBase : public UUserWidget
{
	GENERATED_BODY()

protected:
	
	UPROPERTY(meta = (BindWidget))
	class UButton* YesButton;

	UPROPERTY(meta = (BindWidget))
	UButton* NoButton;
	
	UFUNCTION()
	void OnYesButtonClicked();

	UFUNCTION()
	void OnNoButtonClicked();
	
	virtual void NativeConstruct() override;
};
