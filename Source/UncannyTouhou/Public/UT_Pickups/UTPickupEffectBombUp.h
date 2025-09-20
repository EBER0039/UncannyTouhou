// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UT_Pickups/UTPickupEffect.h"
#include "UTPickupEffectBombUp.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UNCANNYTOUHOU_API UUTPickupEffectBombUp : public UUTPickupEffect
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere)
	int BombsAmount;

	UUTPickupEffectBombUp();

public:

	void Apply() override;
	
};
