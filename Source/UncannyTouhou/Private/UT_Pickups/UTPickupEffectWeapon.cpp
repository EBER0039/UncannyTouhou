// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Pickups/UTPickupEffectWeapon.h"
#include "../UncannyTouhouCharacter.h"
#include "Kismet/GameplayStatics.h"

UUTPickupEffectWeapon::UUTPickupEffectWeapon()
{

}

void UUTPickupEffectWeapon::Apply() 
{
	Cast<AUncannyTouhouCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0))->AttachWeapon(weaponToAttach);
}