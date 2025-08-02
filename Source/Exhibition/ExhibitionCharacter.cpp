#include "ExhibitionCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

AExhibitionCharacter::AExhibitionCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	PrimaryActorTick.bCanEverTick = true;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void AExhibitionCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AExhibitionCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsCameraLerpingToPopup)
	{
		CameraLerpAlpha += DeltaTime / 0.75f;
		CameraLerpAlpha = FMath::Clamp(CameraLerpAlpha, 0.0f, 1.0f);

		FRotator NewRotation = FMath::Lerp(CameraOriginalBoomRotation, CameraTargetBoomRotation, CameraLerpAlpha);
		float NewArmLength = FMath::Lerp(CameraOriginalBoomArmLength, CameraTargetBoomArmLength, CameraLerpAlpha);
		FVector NewSocketOffset = FMath::Lerp(CameraOriginalBoomSocketOffset, CameraTargetBoomSocketOffset, CameraLerpAlpha);

		CameraBoom->SetWorldRotation(NewRotation);
		CameraBoom->TargetArmLength = NewArmLength;
		CameraBoom->SocketOffset = NewSocketOffset;

		if (CameraLerpAlpha >= 1.0f)
		{
			bIsCameraLerpingToPopup = false;
		}
	}

	if (bIsCameraLerpingBack)
	{
		CameraLerpAlpha += DeltaTime / 0.4f;
		CameraLerpAlpha = FMath::Clamp(CameraLerpAlpha, 0.0f, 1.0f);

		FRotator NewRotation = FMath::Lerp(CameraOriginalBoomRotation, CachedGameplayBoomRotation, CameraLerpAlpha);
		float NewArmLength = FMath::Lerp(CameraOriginalBoomArmLength, CachedGameplayBoomArmLength, CameraLerpAlpha);
		FVector NewSocketOffset = FMath::Lerp(CameraOriginalBoomSocketOffset, CachedGameplayBoomSocketOffset, CameraLerpAlpha);

		CameraBoom->SetWorldRotation(NewRotation);
		CameraBoom->TargetArmLength = NewArmLength;
		CameraBoom->SocketOffset = NewSocketOffset;

		if (CameraLerpAlpha >= 1.0f)
		{
			bIsCameraLerpingBack = false;
			CameraBoom->bUsePawnControlRotation = true;

			// Restore player input/game mode here!
			APlayerController* PC = Cast<APlayerController>(GetController());
			if (PC)
			{
				EnableInput(PC);
				PC->SetInputMode(FInputModeGameOnly());
				PC->bShowMouseCursor = false;
			}
		}
	}
}


void AExhibitionCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AExhibitionCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AExhibitionCharacter::Look);
	}
}

void AExhibitionCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection   = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AExhibitionCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	if (Controller)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AExhibitionCharacter::StartCameraLerpToPopup()
{
	if (!bIsCameraLerpingToPopup && !bIsCameraLerpingBack)
	{
		CachedGameplayBoomRotation     = CameraBoom->GetComponentRotation();
		CachedGameplayBoomArmLength    = CameraBoom->TargetArmLength;
		CachedGameplayBoomSocketOffset = CameraBoom->SocketOffset;
	}

	bIsCameraLerpingToPopup = true;
	CameraLerpAlpha = 0.0f;

	CameraOriginalBoomRotation     = CameraBoom->GetComponentRotation();
	CameraOriginalBoomArmLength    = CameraBoom->TargetArmLength;
	CameraOriginalBoomSocketOffset = CameraBoom->SocketOffset;

	CameraTargetBoomRotation     = FRotator(0.f, 140.f, 0.f);
	CameraTargetBoomArmLength    = 100.f;
	CameraTargetBoomSocketOffset = FVector(0.f, 0.f, 70.f);

	CameraBoom->bUsePawnControlRotation = false;
}

void AExhibitionCharacter::StartCameraLerpBackToGameplay()
{
	bIsCameraLerpingBack = true;
	CameraLerpAlpha = 0.0f;

	CameraOriginalBoomRotation     = CameraBoom->GetComponentRotation();
	CameraOriginalBoomArmLength    = CameraBoom->TargetArmLength;
	CameraOriginalBoomSocketOffset = CameraBoom->SocketOffset;
}
