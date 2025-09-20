// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UT_Pickups/UTPickupEffect.h"
#include "UTPickupEffectLifeUp.generated.h"

/**
 * 
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UNCANNYTOUHOU_API UUTPickupEffectLifeUp : public UUTPickupEffect
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere)
	int LivesAmount;

	UUTPickupEffectLifeUp();

public:

	void Apply() override;
};
