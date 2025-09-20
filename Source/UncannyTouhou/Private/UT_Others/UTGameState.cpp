// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Others/UTGameState.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"

AUTGameState::AUTGameState()
{
	lifeCounter = 5;
	bombCounter = 3;
	currentScore = 0;
	totalScore = 0;

	ArenaPosition = FVector(1500.0f, 1700.0f, 96.0f);
	ShopPosition = FVector(14900.0f, -200.0f, 96.0f);
	BossPosition = FVector(3000.0f, 3000.0f, 96.0f);
}

void AUTGameState::UTAddScore(int score)
{
	currentScore += score;
	totalScore += score;
	UE_LOG(LogTemp, Warning, TEXT("Score: %d"), totalScore);
}

void AUTGameState::UTRemoveScore(int score)
{
	currentScore -= score;
}

void AUTGameState::UTTeleport(FVector position)
{
	UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)->GetCapsuleComponent()->SetWorldLocation(position);
}

void AUTGameState::SetWaveManager(AUTWaveManager* waveManagerPointer)
{
	WaveManager = waveManagerPointer;
}
