// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepGameMode.h"
#include "RuinSweepCharacter.h"
#include "RuinSweepEnemy.h"
#include "RuinSweepPlayerController.h"
#include "RuinSweepHUD.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
#include "RuinSweep.h"

ARuinSweepGameMode::ARuinSweepGameMode()
{
	DefaultPawnClass = ARuinSweepCharacter::StaticClass();
	PlayerControllerClass = ARuinSweepPlayerController::StaticClass();
	HUDClass = ARuinSweepHUD::StaticClass();
}

void ARuinSweepGameMode::BeginPlay()
{
	Super::BeginPlay();

	const FVector ArenaCenter = FVector::ZeroVector;
	SpawnArena(ArenaCenter);

	for (int32 Index = 0; Index < EnemyCount; ++Index)
	{
		const float Angle = (360.f / EnemyCount) * Index;
		const FVector Offset(FMath::Cos(FMath::DegreesToRadians(Angle)) * SpawnRadius,
			FMath::Sin(FMath::DegreesToRadians(Angle)) * SpawnRadius, 120.f);
		SpawnEnemyAt(ArenaCenter + Offset);
	}
}

void ARuinSweepGameMode::SpawnArena(const FVector& Center)
{
	UStaticMesh* FloorMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
	if (!FloorMesh)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AStaticMeshActor* Floor = GetWorld()->SpawnActor<AStaticMeshActor>(Center, FRotator::ZeroRotator, SpawnParams);
	if (Floor)
	{
		UStaticMeshComponent* MeshComp = Floor->GetStaticMeshComponent();
		if (MeshComp)
		{
			MeshComp->SetStaticMesh(FloorMesh);
			MeshComp->SetWorldScale3D(FVector(50.f, 50.f, 1.f));
			MeshComp->SetMobility(EComponentMobility::Static);
		}
	}

	GetWorld()->SpawnActor<APlayerStart>(Center + FVector(0.f, 0.f, 300.f), FRotator::ZeroRotator, SpawnParams);
}

void ARuinSweepGameMode::SpawnEnemyAt(const FVector& Location)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	GetWorld()->SpawnActor<ARuinSweepEnemy>(Location, FRotator::ZeroRotator, SpawnParams);
}

void ARuinSweepGameMode::RegisterEnemyKill(int32 Points)
{
	if (bMatchWon)
	{
		return;
	}

	Score += Points;
	UE_LOG(LogRuinSweep, Log, TEXT("Score: %d"), Score);
	CheckVictory();
}

void ARuinSweepGameMode::CheckVictory()
{
	if (Score >= WinScore)
	{
		bMatchWon = true;
		UE_LOG(LogRuinSweep, Log, TEXT("Victory! Score reached %d"), Score);

		if (UWorld* World = GetWorld())
		{
			UGameplayStatics::SetGamePaused(World, true);
		}
	}
}
