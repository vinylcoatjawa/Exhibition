// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ExhibitionGameMode.generated.h"

UCLASS(minimalapi)
class AExhibitionGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AExhibitionGameMode();

	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<class UUIBase> UIBaseClass;

	UPROPERTY()
	UUIBase* UIBaseInstance = nullptr;



protected:

	UPROPERTY(EditAnywhere, Category="Layout")
	float CornerReserveSize = 300.f; 

	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;

	UPROPERTY(EditAnywhere, Category="Layout")
	FVector2D LayoutCenter = FVector2D(0.f, 0.f);

	UPROPERTY(EditAnywhere, Category="Layout")
	FVector2D LayoutExtent = FVector2D(2500.f, 2500.f); // half-extents => 5000x5000

	UPROPERTY(EditAnywhere, Category="Layout")
	float LayoutMinDistance = 300.f; // separation between any two points

	UPROPERTY(EditAnywhere, Category="Layout")
	int32 MaxAttemptsPerPoint = 2000; // try this many candidates per point before restarting

	// One-call randomizer: generates points then moves player + stations
	

	
	
};



