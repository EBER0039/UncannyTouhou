// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UTPickupEffect.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UNCANNYTOUHOU_API UUTPickupEffect : public UActorComponent
{
	GENERATED_BODY()
protected:
	UUTPickupEffect();
public:	
	virtual void Apply();
};