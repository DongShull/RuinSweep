// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "RuinSweepEnemy.generated.h"

class UStaticMeshComponent;
class UBoxComponent;

UCLASS()
class ARuinSweepEnemy : public APawn
{
	GENERATED_BODY()

public:
	ARuinSweepEnemy();

	void ReceiveHit(float Damage, AActor* InstigatorActor);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void ChasePlayer(float DeltaSeconds);
	void TryAttackPlayer();

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	UStaticMeshComponent* BodyMesh;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	UBoxComponent* HitBox;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	float MoveSpeed = 220.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	float AttackRange = 120.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	float AttackDamage = 12.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	float AttackCooldown = 1.2f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	float MaxHealth = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	int32 ScoreValue = 10;

	float CurrentHealth = 30.f;
	float LastAttackTime = -1000.f;
};
