// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UT_Pickups/UTPickupEffect.h"
#include "UTWeapon.h"
#include "UTPickupEffectWeapon.generated.h"

/**
 * 
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UNCANNYTOUHOU_API UUTPickupEffectWeapon : public UUTPickupEffect
{
	GENERATED_BODY()
	
	UUTPickupEffectWeapon();

public:
	void Apply() override;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AUTWeapon> weaponToAttach;
};
