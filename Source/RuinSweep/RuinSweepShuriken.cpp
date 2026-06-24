// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepShuriken.h"
#include "RuinSweepEnemy.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "RuinSweep.h"

ARuinSweepShuriken::ARuinSweepShuriken()
{
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(18.f);
	Collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Collision->SetCollisionObjectType(ECC_WorldDynamic);
	Collision->SetCollisionResponseToAllChannels(ECR_Ignore);
	Collision->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	Collision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Collision->SetGenerateOverlapEvents(true);
	RootComponent = Collision;

	VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
	VisualRoot->SetupAttachment(Collision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = Collision;
	ProjectileMovement->InitialSpeed = 4000.f;
	ProjectileMovement->MaxSpeed = 4000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->ProjectileGravityScale = 0.f;
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->bSweepCollision = true;

	UStaticMesh* BladeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (BladeMesh)
	{
		const float BladeAngles[] = { 0.f, 45.f, 90.f, 135.f };
		for (int32 Index = 0; Index < UE_ARRAY_COUNT(BladeAngles); ++Index)
		{
			UStaticMeshComponent* Blade = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Blade_%d"), Index));
			Blade->SetupAttachment(VisualRoot);
			Blade->SetStaticMesh(BladeMesh);
			Blade->SetRelativeScale3D(FVector(0.06f, 0.55f, 0.04f));
			Blade->SetRelativeRotation(FRotator(0.f, BladeAngles[Index], 0.f));
			Blade->SetCollisionEnabled(ECollisionEnabled::NoCollision);

			if (UMaterialInstanceDynamic* BladeMat = Blade->CreateAndSetMaterialInstanceDynamic(0))
			{
				BladeMat->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.12f, 0.14f, 0.18f));
			}
		}

		UStaticMeshComponent* Hub = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Hub"));
		Hub->SetupAttachment(VisualRoot);
		Hub->SetStaticMesh(BladeMesh);
		Hub->SetRelativeScale3D(FVector(0.18f, 0.18f, 0.06f));
		Hub->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	Collision->OnComponentBeginOverlap.AddDynamic(this, &ARuinSweepShuriken::OnProjectileOverlap);
}

void ARuinSweepShuriken::BeginPlay()
{
	Super::BeginPlay();
	SetLifeSpan(3.f);
}

void ARuinSweepShuriken::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (VisualRoot)
	{
		VisualRoot->AddLocalRotation(FRotator(0.f, SpinSpeed * DeltaSeconds, 0.f));
	}

	if (bHasHit)
	{
		return;
	}

	const FVector Start = GetActorLocation();
	const FVector End = Start + GetVelocity().GetSafeNormal() * 80.f;
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(RuinSweepShurikenSweep), false, this);
	Params.AddIgnoredActor(InstigatorActor.Get());

	if (GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(18.f), Params))
	{
		if (ARuinSweepEnemy* Enemy = Cast<ARuinSweepEnemy>(Hit.GetActor()))
		{
			ApplyDamageToEnemy(Enemy);
		}
	}
}

void ARuinSweepShuriken::Launch(const FVector& Direction, float Speed, float Damage, AActor* DamageInstigator)
{
	DamageAmount = Damage;
	InstigatorActor = DamageInstigator;

	const FVector NormalizedDirection = Direction.GetSafeNormal();
	if (ProjectileMovement)
	{
		ProjectileMovement->Velocity = NormalizedDirection * Speed;
	}
}

void ARuinSweepShuriken::ApplyDamageToEnemy(ARuinSweepEnemy* Enemy)
{
	if (bHasHit || !Enemy)
	{
		return;
	}

	bHasHit = true;
	Enemy->ReceiveHit(DamageAmount, InstigatorActor.Get());
	Destroy();
}

void ARuinSweepShuriken::OnProjectileOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bHasHit || !OtherActor || OtherActor == this || OtherActor == InstigatorActor.Get())
	{
		return;
	}

	if (ARuinSweepEnemy* Enemy = Cast<ARuinSweepEnemy>(OtherActor))
	{
		ApplyDamageToEnemy(Enemy);
	}
}
