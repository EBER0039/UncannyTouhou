// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Pickups/UTPickupEffectBombUp.h"
#include "UT_Others/UTGameState.h"

UUTPickupEffectBombUp::UUTPickupEffectBombUp() {
	BombsAmount = 1;
}

void UUTPickupEffectBombUp::Apply() {
	Cast<AUTGameState>(GetWorld()->GetGameState())->bombCounter += BombsAmount;
}