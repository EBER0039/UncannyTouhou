// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../UT_Pickups/UTPickup.h"
#include "UTShopManager.generated.h"

UCLASS()
class UNCANNYTOUHOU_API AUTShopManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AUTShopManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void MyLateBeginPlay();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void GenerateShop(int currentWave);
	void ClearShop();

public:
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<AUTPickup>> PickupSubclassList;

	UPROPERTY(EditAnywhere)
	TArray<FVector> SocketList;

	TArray<AUTPickup*> PickupList;

	int lifePrice;
	int bombPrice;

	int price;

	int lifeBought;
	int bombBought;

	AUTGameState* currentGameState;
};
