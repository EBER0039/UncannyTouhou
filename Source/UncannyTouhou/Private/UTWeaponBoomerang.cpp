// Fill out your copyright notice in the Description page of Project Settings.


#include "UTWeaponBoomerang.h"
#include "UTProjectileBoomerang.h"


AUTWeaponBoomerang::AUTWeaponBoomerang()
{
    FireRate = 1.0f;         // Exemple : 1 tir toutes les 0.5 secondes
    ProjectileSpeed = 1000.f; // Exemple de vitesse adaptée
    bIsPlayerWeapon = true;

    // Assignez la classe de projectile retournant
    ProjectileClass = AUTProjectileBoomerang::StaticClass();
}