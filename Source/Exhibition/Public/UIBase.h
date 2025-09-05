#pragma once
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "UIBase.generated.h"

class UButton;

UCLASS()
class EXHIBITION_API UUIBase : public UUserWidget
{
	GENERATED_BODY()
public:
	/** Can be called from BP or code */
	UFUNCTION(BlueprintCallable, Category="UI")
	void ResetSession();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Layout")
	FVector2D BoundsCenter = FVector2D::ZeroVector;   // center of your play area (0,0)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Layout")
	FVector2D BoundsExtent = FVector2D(2500.f, 2500.f); // half-size => 5000 x 5000

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Layout")
	float MinDistance = 300.f; // minimum spacing between stations (uu)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Layout")
	int32 MaxPlacementAttempts = 20000; // safety cap


protected:
	UPROPERTY(meta=(BindWidget))
	UButton* ResetButton = nullptr;
	UPROPERTY(meta=(BindWidget)) UTextBlock* RemainingText = nullptr;
	UPROPERTY(meta=(BindWidget)) UTextBlock* CorrectText   = nullptr;
	
	UFUNCTION() void RefreshStats();

	virtual void NativeConstruct() override;
	
	

	UFUNCTION()
	void OnResetClicked();
};
