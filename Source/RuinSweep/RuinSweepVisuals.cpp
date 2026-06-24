// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepVisuals.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "RuinSweep.h"

bool RuinSweepVisuals::ApplyMannequinVisuals(USkeletalMeshComponent* MeshComponent, const TCHAR* MeshPath, const TCHAR* ContextLabel, bool bApplyCharacterOffset)
{
	if (!MeshComponent)
	{
		UE_LOG(LogRuinSweep, Error, TEXT("[%s] Mesh component is null."), ContextLabel);
		return false;
	}

	USkeletalMesh* Mesh = LoadObject<USkeletalMesh>(nullptr, MeshPath);
	if (!Mesh)
	{
		UE_LOG(LogRuinSweep, Error, TEXT("[%s] Failed to load mesh: %s"), ContextLabel, MeshPath);
		return false;
	}

	MeshComponent->SetSkeletalMesh(Mesh);
	if (bApplyCharacterOffset)
	{
		MeshComponent->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		MeshComponent->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	}
	MeshComponent->SetVisibility(true, true);
	MeshComponent->MarkRenderStateDirty();

	if (UClass* AnimClass = LoadClass<UAnimInstance>(nullptr, UnarmedAnimBlueprintPath))
	{
		MeshComponent->SetAnimInstanceClass(AnimClass);
	}
	else
	{
		UE_LOG(LogRuinSweep, Warning, TEXT("[%s] Anim blueprint not found, using reference pose."), ContextLabel);
	}

	UE_LOG(LogRuinSweep, Log, TEXT("[%s] Applied mesh %s"), ContextLabel, *Mesh->GetName());
	return true;
}
