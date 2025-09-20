// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Pickups/UTPickupEffectSound.h"
#include "Kismet/GameplayStatics.h"

UUTPickupEffectSound::UUTPickupEffectSound() {
}

void UUTPickupEffectSound::Apply() {
	if (sfx) {
		UGameplayStatics::PlaySound2D(this, sfx);
	}
}