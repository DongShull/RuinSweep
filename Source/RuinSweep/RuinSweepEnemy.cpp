// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepEnemy.h"
#include "RuinSweepGameMode.h"
#include "RuinSweepVisuals.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Navigation/PathFollowingComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "EngineUtils.h"
#include "RuinSweep.h"

ARuinSweepEnemy::ARuinSweepEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AAIController::StaticClass();

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = false;
	Movement->RotationRate = FRotator(0.f, 600.f, 0.f);
	Movement->MaxWalkSpeed = 320.f;
	Movement->MaxAcceleration = 2048.f;

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> EnemyMeshAsset(RuinSweepVisuals::EnemyMeshPath);
	static ConstructorHelpers::FClassFinder<UAnimInstance> AnimBlueprintAsset(RuinSweepVisuals::UnarmedAnimBlueprintPath);
	if (EnemyMeshAsset.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(EnemyMeshAsset.Object);
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	}

	if (AnimBlueprintAsset.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(AnimBlueprintAsset.Class);
	}

	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GetMesh()->SetCollisionResponseToAllChannels(ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
}

void ARuinSweepEnemy::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	RuinSweepVisuals::ApplyMannequinVisuals(GetMesh(), RuinSweepVisuals::EnemyMeshPath, TEXT("Enemy"));
}

FVector ARuinSweepEnemy::GetEyeLocation() const
{
	return GetActorLocation() + FVector(0.f, 0.f, 60.f);
}

void ARuinSweepEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bIsDead)
	{
		return;
	}

	AActor* Target = FindFallbackTarget();
	if (!Target)
	{
		ResetCombatTiming(nullptr);
		return;
	}

	if (CombatTarget != Target)
	{
		ResetCombatTiming(Target);
	}

	const FVector ToTarget = Target->GetActorLocation() - GetActorLocation();
	const float DistanceToTarget = ToTarget.Size();
	const FRotator TargetRotation(0.f, ToTarget.Rotation().Yaw, 0.f);
	SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaSeconds, 7.f));

	FVector DesiredLocation = GetFallbackDesiredLocation(Target);
	FVector MoveDirection = DesiredLocation - GetActorLocation();
	MoveDirection.Z = 0.f;

	const FVector SeparationDirection = GetSeparationDirection();
	if (!SeparationDirection.IsNearlyZero())
	{
		MoveDirection += SeparationDirection * SeparationStrength * SeparationRadius;
	}

	if (DistanceToTarget < CloseCombatDistance)
	{
		MoveDirection -= ToTarget.GetSafeNormal2D() * PreferredCombatDistance;
	}

	if (!bAttackBurstActive && TargetDetectionStartTime >= 0.f)
	{
		FVector StrafeDirection = FVector::CrossProduct(FVector::UpVector, ToTarget.GetSafeNormal2D()).GetSafeNormal();
		if (GetUniqueID() % 2 == 0)
		{
			StrafeDirection *= -1.f;
		}
		MoveDirection += StrafeDirection * RepositionStrafeStrength;
	}

	if (MoveDirection.SizeSquared2D() > FMath::Square(MoveAcceptanceRadius))
	{
		const FVector MoveTarget = GetActorLocation() + MoveDirection.GetSafeNormal2D() * FMath::Min(MoveDirection.Size2D(), 650.f);
		if (AAIController* AIController = Cast<AAIController>(GetController()))
		{
			const float CurrentTime = GetWorld()->GetTimeSeconds();
			if (CurrentTime - LastMoveRequestTime >= MoveRequestInterval)
			{
				AIController->MoveToLocation(MoveTarget, MoveAcceptanceRadius, true);
				LastMoveRequestTime = CurrentTime;
			}
		}
		AddMovementInput(MoveDirection.GetSafeNormal2D(), FallbackMoveScale);
	}
	else if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
	}

	const float CurrentTime = GetWorld()->GetTimeSeconds();
	if (DistanceToTarget > FireDistance || !HasLineOfSightToFallbackTarget(Target))
	{
		TargetDetectionStartTime = -1.f;
		bAttackBurstActive = false;
		NextCombatStateChangeTime = CurrentTime + 0.25f;
		return;
	}

	if (TargetDetectionStartTime < 0.f)
	{
		TargetDetectionStartTime = CurrentTime;
		NextCombatStateChangeTime = CurrentTime + DetectionDelay;
		return;
	}

	if (CurrentTime - TargetDetectionStartTime < DetectionDelay)
	{
		return;
	}

	UpdateCombatTiming(CurrentTime);

	if (bAttackBurstActive)
	{
		TryMeleeAttack(Target, DistanceToTarget);
	}
}

AActor* ARuinSweepEnemy::FindFallbackTarget() const
{
	AActor* BestTarget = nullptr;
	float BestDistanceSq = TNumericLimits<float>::Max();

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		const APlayerController* PlayerController = It->Get();
		APawn* Pawn = PlayerController ? PlayerController->GetPawn() : nullptr;
		if (!IsValid(Pawn))
		{
			continue;
		}

		const float DistanceSq = FVector::DistSquared(GetActorLocation(), Pawn->GetActorLocation());
		if (DistanceSq < BestDistanceSq)
		{
			BestDistanceSq = DistanceSq;
			BestTarget = Pawn;
		}
	}

	return BestTarget;
}

bool ARuinSweepEnemy::HasLineOfSightToFallbackTarget(AActor* Target) const
{
	if (!Target)
	{
		return false;
	}

	FHitResult Hit;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(RuinSweepEnemyLOS), false, this);
	const FVector Start = GetEyeLocation();
	const FVector End = Target->GetActorLocation() + FVector(0.f, 0.f, 60.f);

	if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams))
	{
		return true;
	}

	return Hit.GetActor() == Target;
}

FVector ARuinSweepEnemy::GetFallbackDesiredLocation(AActor* Target) const
{
	if (!Target)
	{
		return GetActorLocation();
	}

	const FVector TargetLocation = Target->GetActorLocation();
	const FVector FromTarget = (GetActorLocation() - TargetLocation).GetSafeNormal2D();
	const FVector BaseDirection = FromTarget.IsNearlyZero() ? -Target->GetActorForwardVector().GetSafeNormal2D() : FromTarget;
	const FVector RightDirection = FVector::CrossProduct(FVector::UpVector, BaseDirection).GetSafeNormal();

	const int32 Slot = static_cast<int32>(GetUniqueID() % 7);
	const float NormalizedSlot = (static_cast<float>(Slot) - 3.f) / 3.f;
	const float DistanceOffset = (Slot % 2 == 0) ? 110.f : -70.f;

	return TargetLocation + BaseDirection * (PreferredCombatDistance + DistanceOffset)
		+ RightDirection * NormalizedSlot * StrafeSpreadRadius;
}

FVector ARuinSweepEnemy::GetSeparationDirection() const
{
	FVector Separation = FVector::ZeroVector;

	for (TActorIterator<ARuinSweepEnemy> It(GetWorld()); It; ++It)
	{
		const ARuinSweepEnemy* OtherEnemy = *It;
		if (!OtherEnemy || OtherEnemy == this || OtherEnemy->IsDead())
		{
			continue;
		}

		const FVector Away = GetActorLocation() - OtherEnemy->GetActorLocation();
		const float Distance = Away.Size2D();
		if (Distance > KINDA_SMALL_NUMBER && Distance < SeparationRadius)
		{
			Separation += Away.GetSafeNormal2D() * (1.f - Distance / SeparationRadius);
		}
	}

	return Separation.GetSafeNormal2D();
}

void ARuinSweepEnemy::ResetCombatTiming(AActor* NewTarget)
{
	CombatTarget = NewTarget;
	TargetDetectionStartTime = -1.f;
	NextCombatStateChangeTime = 0.f;
	bAttackBurstActive = false;
}

void ARuinSweepEnemy::UpdateCombatTiming(float CurrentTime)
{
	if (CurrentTime < NextCombatStateChangeTime)
	{
		return;
	}

	if (bAttackBurstActive)
	{
		bAttackBurstActive = false;
		NextCombatStateChangeTime = CurrentTime + FMath::FRandRange(RepositionMinSeconds, RepositionMaxSeconds);
		return;
	}

	bAttackBurstActive = true;
	NextCombatStateChangeTime = CurrentTime + FMath::FRandRange(AttackBurstMinSeconds, AttackBurstMaxSeconds);
}

void ARuinSweepEnemy::TryMeleeAttack(AActor* Target, float DistanceToTarget)
{
	if (!Target || DistanceToTarget > MeleeRange)
	{
		return;
	}

	const float Now = GetWorld()->GetTimeSeconds();
	if (Now - LastAttackTime < 0.8f)
	{
		return;
	}

	LastAttackTime = Now;
	UGameplayStatics::ApplyDamage(Target, AttackDamage, GetController(), this, UDamageType::StaticClass());
}

void ARuinSweepEnemy::ReceiveHit(float Damage, AActor* InstigatorActor)
{
	if (bIsDead)
	{
		return;
	}

	CurrentHealth -= Damage;
	if (CurrentHealth > 0.f)
	{
		return;
	}

	bIsDead = true;
	GetCharacterMovement()->StopMovementImmediately();

	if (ARuinSweepGameMode* GameMode = GetWorld()->GetAuthGameMode<ARuinSweepGameMode>())
	{
		GameMode->RegisterEnemyKill(ScoreValue);
	}

	Destroy();
}
