// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Others/UTShopManager.h"
#include "UT_Others/UTGameState.h"

// Sets default values
AUTShopManager::AUTShopManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	lifePrice = 2000;
	bombPrice = 500;

	price = 0;

	lifeBought = 0;
	bombBought = 0;

	PickupSubclassList.Reserve(10);
	PickupSubclassList.AddDefaulted(2);

	SocketList.Reserve(1);
	SocketList.AddDefaulted(5);

	PickupList.Reserve(1);
	PickupList.AddDefaulted(5);
}

// Called when the game starts or when spawned
void AUTShopManager::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle UnusedHandle;
	GetWorldTimerManager().SetTimer(UnusedHandle, this, &AUTShopManager::MyLateBeginPlay, 0.1, false);
}

void AUTShopManager::MyLateBeginPlay()
{
	currentGameState = Cast<AUTGameState>(GetWorld()->GetGameState());
	currentGameState->WaveManager->WinEvent.AddDynamic(this, &AUTShopManager::GenerateShop);
}

// Called every frame
void AUTShopManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AUTShopManager::GenerateShop(int currentWave)
{
	ClearShop();

	AUTPickup* lifePickup = GetWorld()->SpawnActor<AUTPickup>(PickupSubclassList[0], SocketList[0], FRotator(0, 0, 0));
	if (lifeBought != 0)
		lifePickup->SetPrice(lifePrice * (lifeBought * 2));
	else
		lifePickup->SetPrice(lifePrice);

	PickupList.Add(lifePickup);

	AUTPickup* bombPickup = GetWorld()->SpawnActor<AUTPickup>(PickupSubclassList[1], SocketList[1], FRotator(0, 0, 0));
	if (bombPickup != 0)
		bombPickup->SetPrice(bombPrice * (bombBought * 2));
	else
		bombPickup->SetPrice(bombPrice);

	PickupList.Add(bombPickup);

	for (int i = 2; i < SocketList.Num(); i++)
	{
		int randomClass;

		randomClass = FMath::RandRange(2, PickupSubclassList.Num() - 1);
		auto className = PickupSubclassList[randomClass];
		AUTPickup* newPickup = GetWorld()->SpawnActor<AUTPickup>(className, SocketList[i], FRotator(0, 0, 0));
		PickupList.Add(newPickup);
	}
}

void AUTShopManager::ClearShop()
{
	for (int i = 0; i < PickupList.Num(); i++)
	{
		if (PickupList[i] != nullptr)
			PickupList[i]->Destroy();
	}
}


