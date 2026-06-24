// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RuinSweepCharacter.generated.h"

UCLASS()
class ARuinSweepCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ARuinSweepCharacter();

	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);
	void StartFire();
	void StopFire();

	void FireTick();

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	class UCameraComponent* Camera;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float MaxHealth = 100.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float AttackDamage = 25.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float AttackRange = 3000.f;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep|Combat")
	float FireInterval = 0.25f;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep|Combat")
	float CurrentHealth = 100.f;

	bool bWantsFire = false;
	float FireCooldown = 0.f;
};
