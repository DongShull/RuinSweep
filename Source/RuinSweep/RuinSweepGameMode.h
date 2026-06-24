// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RuinSweepGameMode.generated.h"

class ARuinSweepEnemy;

UCLASS()
class ARuinSweepGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ARuinSweepGameMode();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "RuinSweep")
	void RegisterEnemyKill(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "RuinSweep")
	int32 GetScore() const { return Score; }

	UFUNCTION(BlueprintCallable, Category = "RuinSweep")
	bool HasWon() const { return bMatchWon; }

protected:
	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	int32 WinScore = 30;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	int32 PointsPerKill = 10;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	int32 EnemyCount = 3;

	UPROPERTY(EditDefaultsOnly, Category = "RuinSweep")
	float SpawnRadius = 1200.f;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	int32 Score = 0;

	UPROPERTY(VisibleAnywhere, Category = "RuinSweep")
	bool bMatchWon = false;

	void SpawnArena(const FVector& Center);
	void SpawnEnemyAt(const FVector& Location);
	void CheckVictory();
};
