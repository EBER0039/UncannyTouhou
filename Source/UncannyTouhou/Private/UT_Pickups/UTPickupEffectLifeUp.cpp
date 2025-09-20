// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Pickups/UTPickupEffectLifeUp.h"
#include "UT_Others/UTGameState.h"

UUTPickupEffectLifeUp::UUTPickupEffectLifeUp() {
	LivesAmount = 1;
}

void UUTPickupEffectLifeUp::Apply() {
	Cast<AUTGameState>(GetWorld()->GetGameState())->lifeCounter += LivesAmount;
}