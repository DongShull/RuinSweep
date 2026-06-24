// Copyright Epic Games, Inc. All Rights Reserved.

#include "RuinSweepHUD.h"
#include "RuinSweepGameMode.h"
#include "RuinSweepCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"

void ARuinSweepHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas)
	{
		return;
	}

	const float X = 40.f;
	float Y = 40.f;
	const FLinearColor TextColor(0.1f, 0.95f, 0.85f);

	if (ARuinSweepGameMode* GameMode = GetWorld()->GetAuthGameMode<ARuinSweepGameMode>())
	{
		const FString ScoreText = FString::Printf(TEXT("Score: %d / 30"), GameMode->GetScore());
		DrawText(ScoreText, FColor::Cyan, X, Y, GEngine->GetMediumFont(), 1.4f);
		Y += 36.f;

		if (GameMode->HasWon())
		{
			DrawText(TEXT("Victory! Ruins cleared."), FColor::Green, X, Y, GEngine->GetLargeFont(), 1.6f);
		}
	}

	if (const ARuinSweepCharacter* Player = Cast<ARuinSweepCharacter>(GetOwningPawn()))
	{
		Y += 36.f;
		const FString HealthText = FString::Printf(TEXT("HP: %.0f"), Player->GetCurrentHealth());
		DrawText(HealthText, FColor::White, X, Y, GEngine->GetSmallFont(), 1.f);
		Y += 24.f;
		const FString Hint = TEXT("WASD | Mouse | LMB throw | Space jump");
		DrawText(Hint, FColor::Silver, X, Y, GEngine->GetSmallFont(), 1.f);
	}
}
