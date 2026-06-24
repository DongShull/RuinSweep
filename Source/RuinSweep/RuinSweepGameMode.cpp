// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepGameMode.h"
#include "RuinSweepCharacter.h"
#include "RuinSweepEnemy.h"
#include "RuinSweepPlayerController.h"
#include "RuinSweepHUD.h"
#include "Components/LightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "NavigationSystem.h"
#include "RuinSweep.h"

namespace RuinSweepArena
{
	static constexpr float CapsuleHalfHeight = 96.f;
	static constexpr float FloorTopZ = 0.f;
}

ARuinSweepGameMode::ARuinSweepGameMode()
{
	DefaultPawnClass = ARuinSweepCharacter::StaticClass();
	PlayerControllerClass = ARuinSweepPlayerController::StaticClass();
	HUDClass = ARuinSweepHUD::StaticClass();
}

void ARuinSweepGameMode::BeginPlay()
{
	Super::BeginPlay();

	BuildArena();
	ArenaCenter = GetSpawnLocationOnGround(FVector::ZeroVector);

	if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		PlayerPawn->SetActorLocation(ArenaCenter, false, nullptr, ETeleportType::TeleportPhysics);
	}

	SpawnEnemies();

	FTimerHandle ValidationTimer;
	GetWorld()->GetTimerManager().SetTimer(ValidationTimer, this, &ARuinSweepGameMode::ValidateRuntimeSetup, 0.5f, false);

	FTimerHandle MovementTimer;
	GetWorld()->GetTimerManager().SetTimer(MovementTimer, this, &ARuinSweepGameMode::ValidateEnemyMovement, 5.f, false);
}

AActor* ARuinSweepGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	const FVector SpawnPoint = GetSpawnLocationOnGround(FVector::ZeroVector);
	if (AActor* ExistingStart = Super::ChoosePlayerStart_Implementation(Player))
	{
		ExistingStart->SetActorLocation(SpawnPoint);
		return ExistingStart;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	return GetWorld()->SpawnActor<APlayerStart>(SpawnPoint, FRotator::ZeroRotator, SpawnParams);
}

void ARuinSweepGameMode::SpawnProp(UStaticMesh* Mesh, const FVector& Location, const FVector& Scale, const FRotator& Rotation)
{
	if (!Mesh || !GetWorld())
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	if (AStaticMeshActor* Prop = GetWorld()->SpawnActor<AStaticMeshActor>(Location, Rotation, SpawnParams))
	{
		if (UStaticMeshComponent* Comp = Prop->GetStaticMeshComponent())
		{
			Comp->SetStaticMesh(Mesh);
			Comp->SetWorldScale3D(Scale);
			Comp->SetMobility(EComponentMobility::Static);
		}
	}
}

void ARuinSweepGameMode::BuildArena()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	UStaticMesh* FloorMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* CylinderMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));

	if (FloorMesh)
	{
		AStaticMeshActor* Floor = World->SpawnActor<AStaticMeshActor>(FVector(0.f, 0.f, RuinSweepArena::FloorTopZ), FRotator::ZeroRotator, SpawnParams);
		if (Floor && Floor->GetStaticMeshComponent())
		{
			UStaticMeshComponent* FloorComp = Floor->GetStaticMeshComponent();
			FloorComp->SetStaticMesh(FloorMesh);
			FloorComp->SetWorldScale3D(FVector(50.f, 50.f, 1.f));
			FloorComp->SetMobility(EComponentMobility::Static);
			FloorComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			FloorComp->SetCollisionResponseToAllChannels(ECR_Block);
		}
	}

	if (CubeMesh)
	{
		SpawnProp(CubeMesh, FVector(800.f, 0.f, 200.f), FVector(2.f, 2.f, 4.f));
		SpawnProp(CubeMesh, FVector(-800.f, 0.f, 200.f), FVector(2.f, 2.f, 4.f));
		SpawnProp(CubeMesh, FVector(0.f, 800.f, 150.f), FVector(3.f, 1.f, 3.f));
		SpawnProp(CubeMesh, FVector(0.f, -800.f, 150.f), FVector(3.f, 1.f, 3.f));
	}

	if (CylinderMesh)
	{
		SpawnProp(CylinderMesh, FVector(400.f, 400.f, 75.f), FVector(2.f, 2.f, 1.5f));
		SpawnProp(CylinderMesh, FVector(-400.f, -400.f, 75.f), FVector(2.f, 2.f, 1.5f));
		SpawnProp(CylinderMesh, FVector(400.f, -400.f, 50.f), FVector(1.5f, 1.5f, 1.f));
		SpawnProp(CylinderMesh, FVector(-400.f, 400.f, 50.f), FVector(1.5f, 1.5f, 1.f));
	}

	if (!Cast<ADirectionalLight>(UGameplayStatics::GetActorOfClass(World, ADirectionalLight::StaticClass())))
	{
		if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(FVector(0.f, 0.f, 800.f), FRotator(-55.f, 35.f, 0.f), SpawnParams))
		{
			Sun->GetLightComponent()->SetIntensity(8.f);
		}
	}

	if (!Cast<ASkyLight>(UGameplayStatics::GetActorOfClass(World, ASkyLight::StaticClass())))
	{
		if (ASkyLight* Sky = World->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams))
		{
			Sky->GetLightComponent()->SetIntensity(1.5f);
			Sky->GetLightComponent()->RecaptureSky();
		}
	}

	if (!Cast<ANavMeshBoundsVolume>(UGameplayStatics::GetActorOfClass(World, ANavMeshBoundsVolume::StaticClass())))
	{
		if (ANavMeshBoundsVolume* NavBounds = World->SpawnActor<ANavMeshBoundsVolume>(FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams))
		{
			NavBounds->SetActorScale3D(FVector(50.f, 50.f, 4.f));
		}

		if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(World))
		{
			NavSys->Build();
		}
	}
}

FVector ARuinSweepGameMode::GetSpawnLocationOnGround(const FVector& HorizontalLocation) const
{
	// Arena floor top is always at FloorTopZ; ignore Template_Default geometry above it.
	return FVector(
		HorizontalLocation.X,
		HorizontalLocation.Y,
		RuinSweepArena::FloorTopZ + RuinSweepArena::CapsuleHalfHeight);
}

void ARuinSweepGameMode::SpawnEnemies()
{
	for (int32 Index = 0; Index < EnemyCount; ++Index)
	{
		const float Angle = (360.f / EnemyCount) * Index;
		const FVector HorizontalOffset(
			FMath::Cos(FMath::DegreesToRadians(Angle)) * SpawnRadius,
			FMath::Sin(FMath::DegreesToRadians(Angle)) * SpawnRadius,
			0.f);
		SpawnEnemyAt(GetSpawnLocationOnGround(HorizontalOffset));
	}
}

void ARuinSweepGameMode::SpawnEnemyAt(const FVector& Location)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	GetWorld()->SpawnActor<ARuinSweepEnemy>(Location, FRotator::ZeroRotator, SpawnParams);
}

void ARuinSweepGameMode::ValidateRuntimeSetup()
{
	int32 EnemyWithAI = 0;
	FString EnemyPositions;
	for (TActorIterator<ARuinSweepEnemy> It(GetWorld()); It; ++It)
	{
		if (It->GetController())
		{
			++EnemyWithAI;
		}

		const FVector Loc = It->GetActorLocation();
		EnemyPositions += FString::Printf(TEXT(" (%.0f,%.0f,%.0f)"), Loc.X, Loc.Y, Loc.Z);
	}

	const ARuinSweepCharacter* Player = Cast<ARuinSweepCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	const float PlayerZ = Player ? Player->GetActorLocation().Z : -1.f;
	const float ExpectedZ = RuinSweepArena::FloorTopZ + RuinSweepArena::CapsuleHalfHeight;

	UE_LOG(LogRuinSweep, Log, TEXT("Validation: PlayerZ=%.1f ExpectedZ=%.1f EnemiesWithAI=%d/%d Enemies:%s"),
		PlayerZ, ExpectedZ, EnemyWithAI, EnemyCount, *EnemyPositions);
}

void ARuinSweepGameMode::ValidateEnemyMovement()
{
	for (TActorIterator<ARuinSweepEnemy> It(GetWorld()); It; ++It)
	{
		if (It->IsDead())
		{
			continue;
		}

		const FVector Loc = It->GetActorLocation();
		const bool bHasAI = It->GetController() != nullptr;
		const float DistToPlayer = FVector::Dist2D(Loc, ArenaCenter);
		UE_LOG(LogRuinSweep, Log, TEXT("Enemy at (%.0f,%.0f,%.0f) AI=%d distToCenter=%.0f"),
			Loc.X, Loc.Y, Loc.Z, bHasAI ? 1 : 0, DistToPlayer);
	}
}

void ARuinSweepGameMode::RegisterEnemyKill(int32 Points)
{
	if (bMatchWon)
	{
		return;
	}

	Score += Points;
	UE_LOG(LogRuinSweep, Log, TEXT("Score: %d / %d"), Score, WinScore);
	CheckVictory();
}

void ARuinSweepGameMode::CheckVictory()
{
	if (Score >= WinScore)
	{
		bMatchWon = true;
		UE_LOG(LogRuinSweep, Log, TEXT("Victory!"));
		UGameplayStatics::SetGamePaused(GetWorld(), true);
	}
}
