// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepPlayerController.h"
#include "RuinSweepCharacter.h"
#include "GameFramework/Character.h"
#include "InputCoreTypes.h"
#include "RuinSweep.h"

ARuinSweepPlayerController::ARuinSweepPlayerController()
{
	bShowMouseCursor = false;
}

void ARuinSweepPlayerController::BeginPlay()
{
	Super::BeginPlay();
	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
}

void ARuinSweepPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	check(InputComponent);

	InputComponent->BindAxis(TEXT("MoveForward"), this, &ARuinSweepPlayerController::OnMoveForward);
	InputComponent->BindAxis(TEXT("MoveRight"), this, &ARuinSweepPlayerController::OnMoveRight);
	InputComponent->BindAxis(TEXT("Turn"), this, &ARuinSweepPlayerController::OnTurn);
	InputComponent->BindAxis(TEXT("LookUp"), this, &ARuinSweepPlayerController::OnLookUp);
	InputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ARuinSweepPlayerController::OnJumpPressed);
	InputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ARuinSweepPlayerController::OnJumpReleased);
	InputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ARuinSweepPlayerController::OnThrowPressed);
	InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ARuinSweepPlayerController::OnThrowPressed);
}

void ARuinSweepPlayerController::OnMoveForward(float Value)
{
	if (ARuinSweepCharacter* PlayerCharacter = Cast<ARuinSweepCharacter>(GetPawn()))
	{
		if (!FMath::IsNearlyZero(Value))
		{
			const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
			PlayerCharacter->AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
		}
	}
}

void ARuinSweepPlayerController::OnMoveRight(float Value)
{
	if (ARuinSweepCharacter* PlayerCharacter = Cast<ARuinSweepCharacter>(GetPawn()))
	{
		if (!FMath::IsNearlyZero(Value))
		{
			const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
			PlayerCharacter->AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
		}
	}
}

void ARuinSweepPlayerController::OnTurn(float Value)
{
	AddYawInput(Value);
}

void ARuinSweepPlayerController::OnLookUp(float Value)
{
	AddPitchInput(Value);
}

void ARuinSweepPlayerController::OnJumpPressed()
{
	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		PlayerCharacter->Jump();
	}
}

void ARuinSweepPlayerController::OnJumpReleased()
{
	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		PlayerCharacter->StopJumping();
	}
}

void ARuinSweepPlayerController::OnThrowPressed()
{
	if (ARuinSweepCharacter* PlayerCharacter = Cast<ARuinSweepCharacter>(GetPawn()))
	{
		PlayerCharacter->ThrowShuriken();
	}
}
