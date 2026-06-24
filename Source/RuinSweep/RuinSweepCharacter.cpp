// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepCharacter.h"
#include "RuinSweepShuriken.h"
#include "RuinSweepVisuals.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "Animation/AnimInstance.h"
#include "UObject/ConstructorHelpers.h"
#include "RuinSweep.h"

ARuinSweepCharacter::ARuinSweepCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.f);
	GetCapsuleComponent()->SetCapsuleSize(34.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.5f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;
	GetCharacterMovement()->MaxWalkSpeed = 600.f;

	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonMesh"));
	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(TEXT("NoCollision"));

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> BodyMeshAsset(RuinSweepVisuals::PlayerMeshPath);
	static ConstructorHelpers::FClassFinder<UAnimInstance> AnimBlueprintAsset(RuinSweepVisuals::UnarmedAnimBlueprintPath);
	if (BodyMeshAsset.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(BodyMeshAsset.Object);
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
		FirstPersonMesh->SetSkeletalMesh(BodyMeshAsset.Object);
	}

	if (AnimBlueprintAsset.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(AnimBlueprintAsset.Class);
		FirstPersonMesh->SetAnimInstanceClass(AnimBlueprintAsset.Class);
	}

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	Camera->SetupAttachment(FirstPersonMesh, TEXT("head"));
	Camera->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.f), FRotator(0.f, 90.f, -90.f));
	Camera->bUsePawnControlRotation = true;
	Camera->bEnableFirstPersonFieldOfView = true;
	Camera->bEnableFirstPersonScale = true;
	Camera->FirstPersonFieldOfView = 70.f;
	Camera->FirstPersonScale = 0.6f;

	ShurikenClass = ARuinSweepShuriken::StaticClass();
}

void ARuinSweepCharacter::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	SetupCharacterMeshes();

	const FVector SpawnLoc = GetShurikenSpawnLocation();
	UE_LOG(LogRuinSweep, Log, TEXT("Shuriken hand spawn Z=%.1f player Z=%.1f"), SpawnLoc.Z, GetActorLocation().Z);
}

void ARuinSweepCharacter::SetupCharacterMeshes()
{
	RuinSweepVisuals::ApplyMannequinVisuals(GetMesh(), RuinSweepVisuals::PlayerMeshPath, TEXT("PlayerBody"));
	RuinSweepVisuals::ApplyMannequinVisuals(FirstPersonMesh, RuinSweepVisuals::PlayerMeshPath, TEXT("PlayerFP"), false);
	FirstPersonMesh->SetRelativeLocation(FVector::ZeroVector);
	FirstPersonMesh->SetRelativeRotation(FRotator::ZeroRotator);

	if (Camera && FirstPersonMesh->GetSkeletalMeshAsset() && FirstPersonMesh->DoesSocketExist(TEXT("head")))
	{
		Camera->AttachToComponent(FirstPersonMesh, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("head"));
		Camera->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.f), FRotator(0.f, 90.f, -90.f));
	}
}

FVector ARuinSweepCharacter::GetEyeLocationForThrow() const
{
	if (Camera)
	{
		return Camera->GetComponentLocation();
	}

	return GetActorLocation() + FVector(0.f, 0.f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.85f);
}

FVector ARuinSweepCharacter::GetShurikenSpawnLocation() const
{
	static const FName HandSocket(TEXT("hand_r"));

	if (FirstPersonMesh && FirstPersonMesh->GetSkeletalMeshAsset() && FirstPersonMesh->DoesSocketExist(HandSocket))
	{
		const FVector SocketLocation = FirstPersonMesh->GetSocketLocation(HandSocket);
		return SocketLocation;
	}

	const FVector EyeLocation = GetEyeLocationForThrow();
	const FVector Forward = GetShurikenSpawnRotation().Vector();
	return EyeLocation + Forward * 35.f + FVector(0.f, 0.f, -15.f);
}

FRotator ARuinSweepCharacter::GetShurikenSpawnRotation() const
{
	if (Camera)
	{
		return Camera->GetComponentRotation();
	}

	return GetControlRotation();
}

void ARuinSweepCharacter::ThrowShuriken()
{
	UWorld* World = GetWorld();
	if (!World || !ShurikenClass)
	{
		return;
	}

	const float Now = World->GetTimeSeconds();
	if (Now < ThrowCooldown)
	{
		return;
	}

	ThrowCooldown = Now + ThrowInterval;

	const FVector SpawnLocation = GetShurikenSpawnLocation();
	const FVector LaunchDirection = GetShurikenSpawnRotation().Vector();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ARuinSweepShuriken* Shuriken = World->SpawnActor<ARuinSweepShuriken>(
		ShurikenClass, SpawnLocation, LaunchDirection.Rotation(), SpawnParams);
	if (Shuriken)
	{
		Shuriken->Launch(LaunchDirection, ShurikenSpeed, ShurikenDamage, this);
		UE_LOG(LogRuinSweep, Log, TEXT("Shuriken spawn Z=%.1f player Z=%.1f"), SpawnLocation.Z, GetActorLocation().Z);
	}
}

float ARuinSweepCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (DamageAmount <= 0.f)
	{
		return 0.f;
	}

	CurrentHealth -= DamageAmount;
	UE_LOG(LogRuinSweep, Log, TEXT("Player took %.0f damage, HP=%.0f"), DamageAmount, CurrentHealth);

	if (CurrentHealth <= 0.f)
	{
		UE_LOG(LogRuinSweep, Warning, TEXT("Player defeated."));
		DisableInput(Cast<APlayerController>(Controller));
	}

	return DamageAmount;
}
