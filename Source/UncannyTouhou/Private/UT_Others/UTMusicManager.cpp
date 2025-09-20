// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Others/UTMusicManager.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/AudioComponent.h"

// Sets default values
AUTMusicManager::AUTMusicManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AUTMusicManager::BeginPlay()
{
	Super::BeginPlay();
	CurrentMusic = UGameplayStatics::SpawnSound2D(GetWorld(), ShopMusic);
}

// Called every frame
void AUTMusicManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


void AUTMusicManager::PlayMusic(MusicType type) {
	if (CurrentMusic != nullptr)
		CurrentMusic->Stop();

	switch (type) {
	case MusicType::BOSS: {
		CurrentMusic = UGameplayStatics::SpawnSound2D(GetWorld(), BossMusic);
		break;
	}
	case MusicType::SHOP: {
		CurrentMusic = UGameplayStatics::SpawnSound2D(GetWorld(), ShopMusic);
		break;
	}
	case MusicType::GAMEOVER: {
		CurrentMusic = UGameplayStatics::SpawnSound2D(GetWorld(), GameOverMusic);
		break;
	}
	case MusicType::BATTLE: {
		CurrentMusic = UGameplayStatics::SpawnSound2D(GetWorld(), RoundMusics[UKismetMathLibrary::RandomIntegerInRange(0, RoundMusics.Num() - 1)]);
		break;
	}
	default:
	{
		break;
	}
	}
}