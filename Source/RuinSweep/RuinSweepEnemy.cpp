// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepEnemy.h"
#include "RuinSweepCharacter.h"
#include "RuinSweepGameMode.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "RuinSweep.h"

ARuinSweepEnemy::ARuinSweepEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
	RootComponent = BodyMesh;

	if (UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")))
	{
		BodyMesh->SetStaticMesh(CubeMesh);
		BodyMesh->SetRelativeScale3D(FVector(1.2f, 1.2f, 2.f));
	}

	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	HitBox->SetupAttachment(BodyMesh);
	HitBox->SetBoxExtent(FVector(60.f, 60.f, 100.f));
	HitBox->SetCollisionProfileName(TEXT("Pawn"));
}

void ARuinSweepEnemy::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void ARuinSweepEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (CurrentHealth <= 0.f)
	{
		return;
	}

	ChasePlayer(DeltaSeconds);
	TryAttackPlayer();
}

void ARuinSweepEnemy::ChasePlayer(float DeltaSeconds)
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		return;
	}

	const FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
	const float Distance = ToPlayer.Size2D();
	if (Distance < AttackRange * 0.8f)
	{
		return;
	}

	const FVector Direction = ToPlayer.GetSafeNormal2D();
	const FVector NewLocation = GetActorLocation() + Direction * MoveSpeed * DeltaSeconds;
	SetActorLocation(NewLocation);

	const FRotator FaceRotation = Direction.Rotation();
	SetActorRotation(FRotator(0.f, FaceRotation.Yaw, 0.f));
}

void ARuinSweepEnemy::TryAttackPlayer()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		return;
	}

	const float Distance = FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation());
	if (Distance > AttackRange)
	{
		return;
	}

	const float Now = GetWorld()->GetTimeSeconds();
	if (Now - LastAttackTime < AttackCooldown)
	{
		return;
	}

	LastAttackTime = Now;
	UGameplayStatics::ApplyDamage(PlayerPawn, AttackDamage, GetController(), this, UDamageType::StaticClass());
}

void ARuinSweepEnemy::ReceiveHit(float Damage, AActor* InstigatorActor)
{
	if (CurrentHealth <= 0.f)
	{
		return;
	}

	CurrentHealth -= Damage;
	if (CurrentHealth > 0.f)
	{
		return;
	}

	if (ARuinSweepGameMode* GameMode = GetWorld()->GetAuthGameMode<ARuinSweepGameMode>())
	{
		GameMode->RegisterEnemyKill(ScoreValue);
	}

	Destroy();
}
