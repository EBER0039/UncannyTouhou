// Fill out your copyright notice in the Description page of Project Settings.


#include "UTWeapon_Base.h"
#include "UTProjectile_Base.h"

AUTWeapon_Base::AUTWeapon_Base()
{
	FireRate = 1.f;
	ProjectileSpeed = 1000.f;
	bIsPlayerWeapon = true;
}

