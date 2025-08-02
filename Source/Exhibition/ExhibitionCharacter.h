// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "ExhibitionCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AExhibitionCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Input Actions */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

public:
	AExhibitionCharacter();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	/** ---- Camera Lerp State ---- */
	bool bIsCameraLerpingToPopup = false;
	bool bIsCameraLerpingBack = false;
	float CameraLerpAlpha = 0.0f;

	// Current lerp start values (updated on each lerp begin)
	FRotator CameraOriginalBoomRotation;
	float    CameraOriginalBoomArmLength = 0.f;
	FVector  CameraOriginalBoomSocketOffset = FVector::ZeroVector;

	// Lerp target values
	FRotator CameraTargetBoomRotation;
	float    CameraTargetBoomArmLength = 0.f;
	FVector  CameraTargetBoomSocketOffset = FVector::ZeroVector;

	// For lerping *back* to gameplay
	FRotator CachedGameplayBoomRotation;
	float    CachedGameplayBoomArmLength = 0.f;
	FVector  CachedGameplayBoomSocketOffset = FVector::ZeroVector;


public:
	// Camera control functions
	void StartCameraLerpToPopup();
	void StartCameraLerpBackToGameplay();
};
