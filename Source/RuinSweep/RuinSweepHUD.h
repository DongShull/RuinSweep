// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RuinSweepHUD.generated.h"

UCLASS()
class ARuinSweepHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
