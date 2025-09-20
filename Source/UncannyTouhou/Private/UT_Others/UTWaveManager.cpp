// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Others/UTWaveManager.h"
#include "UT_Others/UTGameState.h"
#include "UT_Others/UTMusicManager.h" 	
#include "Kismet/GameplayStatics.h"

// Sets default values
AUTWaveManager::AUTWaveManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	if (maxEnemyCount == 0)
		maxEnemyCount = 10;

	EnemyList.Reserve(100);
	EnemyList.AddDefaulted(10);

	EnemySubclassList.Reserve(10);
	EnemySubclassList.AddDefaulted(2);
}

// Called when the game starts or when spawned
void AUTWaveManager::BeginPlay()
{
	Cast<AUTGameState>(GetWorld()->GetGameState())->SetWaveManager(this);

	Super::BeginPlay();

	MusicManager = Cast<AUTMusicManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AUTMusicManager::StaticClass()));

	currentEnemyCount = 0;
	spawnDelay = 1.5f;
	spawnCounter = 0;

	tpDelay = 3;
	hasWon = false;
	isNotGeneratedYet = true;

	waveDifficulty = 1;

	GenerateWave(waveDifficulty);

	isDelegateAdded = false;

}

// Called every frame
void AUTWaveManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (isGenerating)
	{
		spawnTimer += DeltaTime;
		if (spawnTimer >= spawnDelay)
		{
			if (spawnCounter < maxEnemyCount)
			{
				int randomClass;
				randomClass = FMath::RandRange(0, EnemySubclassList.Num() - 1);
				auto className = EnemySubclassList[randomClass];

				float randPosX;
				randPosX = FMath::RandRange(300, 2550);

				float randPosY;
				randPosY = FMath::RandRange(300, 3900);

				AUTEnemies* newEnemy = GetWorld()->SpawnActor<AUTEnemies>(className, FVector(randPosX, randPosY, 100), FRotator(0, 0, 0));
				if (newEnemy)
				{
					EnemyList.Add(newEnemy);
					newEnemy->DeathEvent.AddUObject<AUTWaveManager>(this, &AUTWaveManager::DecreaseCount);

					spawnCounter++;
					currentEnemyCount++;
					spawnTimer = 0;
				}
			}
		}
	}
	
	if (hasWon)
	{
		if (isNotGeneratedYet)
			Win();

		tpTimer += DeltaTime;
		if (tpTimer >= tpDelay)
		{
			Cast<AUTGameState>(GetWorld()->GetGameState())->UTTeleport(Cast<AUTGameState>(GetWorld()->GetGameState())->ShopPosition);
			MusicManager->PlayMusic(MusicType::SHOP);
			hasWon = false;
		}
	}
}

void AUTWaveManager::GenerateWave(int difficulty)
{
	if (isGenerating == false)
	{
		isGenerating = true;
		hasWon = false;

		EnemyList.Empty();
		maxEnemyCount = waveDifficulty * 10;
		tpTimer = 0;

		waveDifficulty++;
		Cast<AUTGameState>(GetWorld()->GetGameState())->waveDifficulty = waveDifficulty;

		MusicManager->PlayMusic(MusicType::BATTLE);
		UE_LOG(LogTemp, Warning, TEXT("je genere de partout"));

	}
}

void AUTWaveManager::DecreaseCount()
{
	currentEnemyCount--;
	UE_LOG(LogTemp, Warning, TEXT("enemy down!"));

	if (currentEnemyCount == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("le gagnage"));
		hasWon = true;
		isGenerating = false;
	}
}

void AUTWaveManager::Win()
{
	isNotGeneratedYet = false;
	WinEvent.Broadcast(waveDifficulty);

	if (isDelegateAdded == false)
	{
		currentShopTP->PlayerTPEvent.AddDynamic(this, &AUTWaveManager::GenerateWave);
		isDelegateAdded = true;
	}
}

void AUTWaveManager::SetShopTP(AUTShopTeleporter* shopTP)
{
	currentShopTP = shopTP;
}

void AUTWaveManager::WaveWon(int difficulty)
{
	UE_LOG(LogTemp, Warning, TEXT("bleb"));
}