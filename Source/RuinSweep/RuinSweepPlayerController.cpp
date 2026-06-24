// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepPlayerController.h"

ARuinSweepPlayerController::ARuinSweepPlayerController()
{
	bShowMouseCursor = false;
	bEnableClickEvents = false;
	bEnableMouseOverEvents = false;
}

void ARuinSweepPlayerController::BeginPlay()
{
	Super::BeginPlay();
	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
}
