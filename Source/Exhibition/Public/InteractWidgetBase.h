#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InteractWidgetBase.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UBorder;
class UTexture2D;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnswered, bool, bCorrect);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPopupClosed);

UCLASS()
class EXHIBITION_API UInteractWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintAssignable, Category="Interact")
	FOnAnswered OnAnswered;
	
	UPROPERTY(BlueprintAssignable, Category="Interact")
	FOnPopupClosed OnPopupClosed;

	// TEMP config (we’ll replace with a DataAsset in the next step)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interact|Config")
	bool bYesIsCorrect = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interact|Config")
	FText QuestionText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interact|Config")
	FText ResultTextAfterAnswer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interact|Config")
	UTexture2D* QRTexture = nullptr;
	
protected:
	
	UPROPERTY(meta=(BindWidget)) UBorder* Border_Background = nullptr;
    UPROPERTY(meta=(BindWidget)) UTextBlock* Text_Prompt = nullptr;
    UPROPERTY(meta=(BindWidget)) UButton* Button_Serious = nullptr;
    UPROPERTY(meta=(BindWidget)) UButton* Button_Satire = nullptr;

    // Result UI
    UPROPERTY(meta=(BindWidget)) UTextBlock* Text_result = nullptr;
    UPROPERTY(meta=(BindWidget)) UImage* Image_QR = nullptr;
    UPROPERTY(meta=(BindWidget)) UButton* Button_Quit = nullptr;
	
	UFUNCTION() void OnButton_SeriousClicked();
	UFUNCTION() void OnButton_SatireClicked();
	UFUNCTION() void OnButton_QuitClicked();
	

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	void ShowQuestionScreen();
	void ShowResultScreen(bool bCorrect);
	
};
