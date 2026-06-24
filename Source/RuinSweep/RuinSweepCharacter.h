// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RuinSweepCharacter.generated.h"

class UCameraComponent;
class USkeletalMeshComponent;
class ARuinSweepShuriken;

UCLASS()
class ARuinSweepCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ARuinSweepCharacter();

	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	void ThrowShuriken();

	float GetCurrentHealth() const { return CurrentHealth; }

	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

protected:
	virtual void BeginPlay() override;

	void SetupCharacterMeshes();
	FVector GetShurikenSpawnLocation() const;
	FRotator GetShurikenSpawnRotation() const;
	FVector GetEyeLocationForThrow() const;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	USkeletalMeshComponent* FirstPersonMesh;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	UCameraComponent* Camera;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	TSubclassOf<ARuinSweepShuriken> ShurikenClass;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float MaxHealth = 100.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float ShurikenDamage = 25.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float ShurikenSpeed = 4000.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float ThrowInterval = 0.3f;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep|Combat")
	float CurrentHealth = 100.f;

	float ThrowCooldown = 0.f;
};
