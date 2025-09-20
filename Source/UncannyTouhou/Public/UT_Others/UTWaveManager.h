// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UT_Enemies/UTEnemies.h"
#include "UTShopTeleporter.h"
#include "UT_Others/UTMusicManager.h"
#include "UTWaveManager.generated.h"


UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWaveWonSignature, int, difficulty);

UCLASS()
class UNCANNYTOUHOU_API AUTWaveManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AUTWaveManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void GenerateWave(int difficulty);

	void DecreaseCount();
	void Win();

	void SetShopTP(AUTShopTeleporter* shopTP);

	UFUNCTION()
	void WaveWon(int difficulty);

	UPROPERTY()
	FWaveWonSignature WinEvent;

public:
	UPROPERTY(EditAnywhere)
	TArray<AUTEnemies*> EnemyList;

	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<AUTEnemies>> EnemySubclassList;

	AUTShopTeleporter* currentShopTP;

	AUTMusicManager* musicManager;

	UPROPERTY(EditAnywhere)
	AUTMusicManager* MusicManager;

	UPROPERTY(EditAnywhere)
	int maxEnemyCount;
	int currentEnemyCount;
	int spawnCounter;
	int waveDifficulty;

	float spawnDelay;
	float spawnTimer;
	float tpDelay;
	float tpTimer;

	bool isGenerating;
	bool isNotGeneratedYet;
	bool hasWon;
	bool isDelegateAdded;
};
