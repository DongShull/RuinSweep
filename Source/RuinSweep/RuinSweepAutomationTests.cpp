// Copyright Epic Games, Inc. All Rights Reserved.

#include "Misc/AutomationTest.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimInstance.h"
#include "RuinSweepVisuals.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FRuinSweepAssetLoadTest,
	"RuinSweep.Assets.MannequinMeshes",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FRuinSweepAssetLoadTest::RunTest(const FString& Parameters)
{
	USkeletalMesh* PlayerMesh = LoadObject<USkeletalMesh>(nullptr, RuinSweepVisuals::PlayerMeshPath);
	TestNotNull(TEXT("Player mannequin mesh"), PlayerMesh);

	USkeletalMesh* EnemyMesh = LoadObject<USkeletalMesh>(nullptr, RuinSweepVisuals::EnemyMeshPath);
	TestNotNull(TEXT("Enemy mannequin mesh"), EnemyMesh);

	UClass* AnimClass = LoadClass<UAnimInstance>(nullptr, RuinSweepVisuals::UnarmedAnimBlueprintPath);
	TestNotNull(TEXT("Unarmed anim blueprint"), AnimClass);

	return true;
}

#endif
