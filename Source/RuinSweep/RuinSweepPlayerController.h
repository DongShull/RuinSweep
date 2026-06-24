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
};
