// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UT_Pickups/UTPickupEffect.h"
#include "UTPickupEffectSound.generated.h"

/**
 * 
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent) )
class UNCANNYTOUHOU_API UUTPickupEffectSound : public UUTPickupEffect
{
	GENERATED_BODY()

protected:

	UPROPERTY(EditAnywhere)
	USoundWave* sfx;

	UUTPickupEffectSound();

public:

	void Apply() override;
};
