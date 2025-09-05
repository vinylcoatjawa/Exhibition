#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BillboardComponent.h"
#include "InteractableBase.generated.h"





class UBoxComponent;
class UStaticMeshComponent;
class UWidgetComponent;
class UInteractWidgetBase;
class UUIBase;

UCLASS()
class EXHIBITION_API AInteractableBase : public AActor
{
	GENERATED_BODY()

public:
	AInteractableBase();

	UFUNCTION() void ApplyVisitedVisual(bool bVisited);

	UFUNCTION(BlueprintCallable, Category="Interactable")
	float GetStationRadius2D() const;

protected:

	void SetGlobalHUDVisibility(bool bVisible);
	UFUNCTION() void HandlePopupClosed();
	
	virtual void BeginPlay() override;

	virtual void OnConstruction(const FTransform& Transform) override;

	/** Mesh for the interactable object */
	//UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Interactable")
	//UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Interactable")
	UBillboardComponent* LogoComponent;
	
	/** Trigger box to detect player proximity */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Interactable")
	UBoxComponent* TriggerBox;

	/** In-world floating text label (optional) */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Interactable")
	UWidgetComponent* FloatingTextWidget;

	/** The class to use for the popup UI */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Interactable|UI")
	TSubclassOf<UInteractWidgetBase> InteractWidgetClass;
	

	UPROPERTY(EditInstanceOnly, Category="Interactable")
	FName StationId = NAME_None;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Interactable|Visual")
	UTexture2D* UnvisitedLogo = nullptr;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Interactable|Visual")
	UTexture2D* VisitedLogo = nullptr;
	
	UPROPERTY(EditInstanceOnly, Category="Interactable|Content", meta=(MultiLine="true"))
	FText PromptText;

	UPROPERTY(EditInstanceOnly, Category="Interactable|Content")
	bool bYesIsCorrect = true;

	UPROPERTY(EditInstanceOnly, Category="Interactable|Content", meta=(MultiLine="true"))
	FText ResultTextAfterAnswer;

	UPROPERTY(EditInstanceOnly, Category="Interactable|Content")
	UTexture2D* QRTexture = nullptr;


	

	/** The spawned popup widget instance (lives while UI is up) */
	UPROPERTY()
	UInteractWidgetBase* PopupWidgetInstance = nullptr;

	UFUNCTION()
	void HandleAnswered(bool bCorrect);
	
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
