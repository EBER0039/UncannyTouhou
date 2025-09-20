// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UT_Enemies/UTEnemies.h"
#include "UTE_tetoPear.generated.h"

/**
 * 
 */
UCLASS()
class UNCANNYTOUHOU_API AUTE_tetoPear : public AUTEnemies
{
	GENERATED_BODY()
	
	void Init() override;

public:
	void Attack(FVector targetPosition) override;
};
