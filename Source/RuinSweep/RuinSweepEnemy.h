// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RuinSweepEnemy.generated.h"

UCLASS()
class ARuinSweepEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	ARuinSweepEnemy();

	void ReceiveHit(float Damage, AActor* InstigatorActor);
	bool IsDead() const { return bIsDead; }

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	AActor* FindFallbackTarget() const;
	bool HasLineOfSightToFallbackTarget(AActor* Target) const;
	FVector GetFallbackDesiredLocation(AActor* Target) const;
	FVector GetSeparationDirection() const;
	void ResetCombatTiming(AActor* NewTarget);
	void UpdateCombatTiming(float CurrentTime);
	void TryMeleeAttack(AActor* Target, float DistanceToTarget);
	FVector GetEyeLocation() const;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float MaxHealth = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float AttackDamage = 12.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float MeleeRange = 160.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	int32 ScoreValue = 10;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float PreferredCombatDistance = 900.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float FireDistance = 4500.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float FallbackMoveScale = 1.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float CloseCombatDistance = 520.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float StrafeSpreadRadius = 520.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float SeparationRadius = 260.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float SeparationStrength = 1.25f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float MoveAcceptanceRadius = 90.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float MoveRequestInterval = 0.35f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float DetectionDelay = 1.35f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float AttackBurstMinSeconds = 0.45f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float AttackBurstMaxSeconds = 0.85f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float RepositionMinSeconds = 1.15f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float RepositionMaxSeconds = 1.85f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Fallback AI")
	float RepositionStrafeStrength = 360.f;

	float CurrentHealth = 30.f;
	float LastMoveRequestTime = -1000.f;
	float TargetDetectionStartTime = -1.f;
	float NextCombatStateChangeTime = 0.f;
	float LastAttackTime = -1000.f;

	bool bAttackBurstActive = false;
	bool bIsDead = false;

	TObjectPtr<AActor> CombatTarget;
};
