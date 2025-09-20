// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "UTWaveManager.h"
#include "UTMusicManager.h"
#include "UTGameState.generated.h"

/*
 * 
 */
UCLASS()
class UNCANNYTOUHOU_API AUTGameState : public AGameStateBase
{
	GENERATED_BODY()

	AUTGameState();

public :

	UFUNCTION()
	void UTAddScore(int score);

	UFUNCTION()
	void UTRemoveScore(int score);

	UFUNCTION()
	void UTTeleport(FVector position);

	UFUNCTION()
	void SetWaveManager(AUTWaveManager* waveManagerPointer);

public :

	bool isPlayerAlive;
	float gameSpeed;

	UPROPERTY(EditAnywhere)
	int lifeCounter;

	UPROPERTY(EditAnywhere)
	int bombCounter;

	UPROPERTY(EditAnywhere)
	int currentScore;

	UPROPERTY(EditAnywhere)
	int totalScore;

	UPROPERTY(EditAnywhere)
	int currentWave;

	UPROPERTY(EditAnywhere)
	int waveDifficulty;

	UPROPERTY(EditAnywhere)
	FVector ArenaPosition;

	UPROPERTY(EditAnywhere)
	FVector ShopPosition;

	UPROPERTY(EditAnywhere)
	FVector BossPosition;

	UPROPERTY()
	AUTWaveManager* WaveManager;

	UPROPERTY(EditAnywhere)
	AUTMusicManager* MusicManager;
};
