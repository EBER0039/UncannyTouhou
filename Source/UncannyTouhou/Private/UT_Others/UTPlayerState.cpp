// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Others/UTPlayerState.h"
#include "UTPlayerController.h"
#include "UT_Others/UTGameState.h"
#include "Kismet/GameplayStatics.h"


AUTPlayerState::AUTPlayerState()
{
	PrimaryActorTick.bCanEverTick = true;
	isAlive = true;
	respawnTime = 2.0f;
}

void AUTPlayerState::BeginPlay()
{
	playerController = Cast<AUTPlayerController>(GetWorld()->GetFirstPlayerController());
	gameState = Cast<AUTGameState>(GetWorld()->GetGameState());
	deathTimer = 0;
	ITimer = 3;


}

void AUTPlayerState::Tick(float DeltaTime)
{
	if (isAlive == false)
	{
		deathTimer += DeltaTime;
		if (deathTimer >= respawnTime && gameState->lifeCounter > 0)
		{
			isRespawnable = true;
		}
	}
	else {
		ITimer += DeltaTime;
	}
}

bool AUTPlayerState::Die()
{
	if (isAlive && ITimer >= 3)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), playerDeathSfx);
		isAlive = false;
		gameState->lifeCounter--;
		isRespawnable = false;

		ITimer = 0;

		if (gameState->lifeCounter == 0)
		{
			playerController->UTGameOver();
			Cast<AUTMusicManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AUTMusicManager::StaticClass()))->PlayMusic(MusicType::GAMEOVER);
		}
		return true;
	}
	return false;
}

void AUTPlayerState::Respawn()
{
	isAlive = true;
	deathTimer = 0;
}