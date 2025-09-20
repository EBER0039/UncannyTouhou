// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "UTPlayerState.generated.h"

/**
 * 
 */

class AUTPlayerController;
class AUTGameState;

UCLASS()
class UNCANNYTOUHOU_API AUTPlayerState : public APlayerState
{
	GENERATED_BODY()

	AUTPlayerState();

	void Tick(float DeltaTime);
	void BeginPlay();
	
public :

	UPROPERTY(EditAnywhere)
	bool isAlive;

	UPROPERTY(EditAnywhere)
	bool isRespawnable;

	UPROPERTY(EditAnywhere)
	AUTPlayerController* playerController;

	UPROPERTY(EditAnywhere)
	USoundWave* playerDeathSfx;

	UPROPERTY(EditAnywhere)
	AUTGameState* gameState;

	float deathTimer;
	float ITimer;
	float respawnTime;

public :

	UFUNCTION()
	bool Die();

	UFUNCTION()
	void Respawn();
	
};
