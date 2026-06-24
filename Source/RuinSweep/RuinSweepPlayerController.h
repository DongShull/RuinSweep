// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RuinSweepPlayerController.generated.h"

UCLASS()
class ARuinSweepPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ARuinSweepPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	void OnThrowPressed();
	void OnMoveForward(float Value);
	void OnMoveRight(float Value);
	void OnTurn(float Value);
	void OnLookUp(float Value);
	void OnJumpPressed();
	void OnJumpReleased();
};
