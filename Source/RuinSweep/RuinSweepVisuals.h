// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

class USkeletalMeshComponent;

namespace RuinSweepVisuals
{
	inline const TCHAR* PlayerMeshPath = TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple");
	inline const TCHAR* EnemyMeshPath = TEXT("/Game/Characters/Mannequins/Meshes/SKM_Quinn_Simple.SKM_Quinn_Simple");
	inline const TCHAR* UnarmedAnimBlueprintPath = TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed.ABP_Unarmed_C");

	bool ApplyMannequinVisuals(USkeletalMeshComponent* MeshComponent, const TCHAR* MeshPath, const TCHAR* ContextLabel, bool bApplyCharacterOffset = true);
}
