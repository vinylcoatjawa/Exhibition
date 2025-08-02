#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableBase.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UWidgetComponent;

UCLASS()
class EXHIBITION_API AInteractableBase : public AActor
{
	GENERATED_BODY()

public:
	AInteractableBase();

protected:
	virtual void BeginPlay() override;

	/** Mesh for the interactable object */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Interactable")
	UStaticMeshComponent* MeshComponent;

	/** Trigger box to detect player proximity */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Interactable")
	UBoxComponent* TriggerBox;

	/** In-world floating text label (optional) */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Interactable")
	UWidgetComponent* FloatingTextWidget;

	/** The class to use for the popup UI */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Interactable|UI")
	TSubclassOf<UUserWidget> InteractWidgetClass;

	/** The class to use for the floating label (for setting widget class in BP, optional) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interactable|UI")
	TSubclassOf<UUserWidget> FloatingTextWidgetClass;

	/** The spawned popup widget instance (lives while UI is up) */
	UPROPERTY()
	UUserWidget* PopupWidgetInstance = nullptr;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
