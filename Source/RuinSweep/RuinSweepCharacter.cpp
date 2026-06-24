// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepCharacter.h"
#include "RuinSweepEnemy.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "RuinSweep.h"

ARuinSweepCharacter::ARuinSweepCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 600.f;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(GetCapsuleComponent());
	Camera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	Camera->bUsePawnControlRotation = true;
}

void ARuinSweepCharacter::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void ARuinSweepCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	check(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ARuinSweepCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ARuinSweepCharacter::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ARuinSweepCharacter::Turn);
	PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ARuinSweepCharacter::LookUp);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ARuinSweepCharacter::StartFire);
	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Released, this, &ARuinSweepCharacter::StopFire);
}

void ARuinSweepCharacter::MoveForward(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void ARuinSweepCharacter::MoveRight(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}

void ARuinSweepCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}

void ARuinSweepCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}

void ARuinSweepCharacter::StartFire()
{
	bWantsFire = true;
	FireTick();
}

void ARuinSweepCharacter::StopFire()
{
	bWantsFire = false;
}

void ARuinSweepCharacter::FireTick()
{
	if (!bWantsFire || !Controller || !Camera)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const float Now = World->GetTimeSeconds();
	if (Now < FireCooldown)
	{
		World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ARuinSweepCharacter::FireTick));
		return;
	}

	FireCooldown = Now + FireInterval;

	const FVector Start = Camera->GetComponentLocation();
	const FVector End = Start + Camera->GetForwardVector() * AttackRange;

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(RuinSweepFire), false, this);
	if (World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		if (ARuinSweepEnemy* Enemy = Cast<ARuinSweepEnemy>(Hit.GetActor()))
		{
			Enemy->ReceiveHit(AttackDamage, this);
		}
	}

	if (bWantsFire)
	{
		World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ARuinSweepCharacter::FireTick));
	}
}

float ARuinSweepCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	CurrentHealth -= AppliedDamage;

	if (CurrentHealth <= 0.f)
	{
		UE_LOG(LogRuinSweep, Warning, TEXT("Player defeated."));
		DisableInput(Cast<APlayerController>(Controller));
	}

	return AppliedDamage;
}
