// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RuinSweepShuriken.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class ARuinSweepEnemy;

UCLASS()
class ARuinSweepShuriken : public AActor
{
	GENERATED_BODY()

public:
	ARuinSweepShuriken();

	void Launch(const FVector& Direction, float Speed, float Damage, AActor* DamageInstigator);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void ApplyDamageToEnemy(ARuinSweepEnemy* Enemy);

	UFUNCTION()
	void OnProjectileOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	USphereComponent* Collision;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	USceneComponent* VisualRoot;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	UProjectileMovementComponent* ProjectileMovement;

	float DamageAmount = 25.f;
	TWeakObjectPtr<AActor> InstigatorActor;
	float SpinSpeed = 1080.f;
	bool bHasHit = false;
};
