// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UTMusicManager.generated.h"

UENUM()
enum class MusicType : uint8 {
	BATTLE,
	BOSS,
	SHOP,
	GAMEOVER
};

UCLASS()
class UNCANNYTOUHOU_API AUTMusicManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AUTMusicManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere)
	TArray<USoundWave*> RoundMusics;

	UPROPERTY(EditAnywhere)
	USoundWave* BossMusic;

	UPROPERTY(EditAnywhere)
	USoundWave* ShopMusic;

	UPROPERTY(EditAnywhere)
	USoundWave* GameOverMusic;

	UAudioComponent* CurrentMusic;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void PlayMusic(MusicType type);
};
