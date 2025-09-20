// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Enemies/UTE_tetoPear.h"
#include "UTWeapon_Base.h"

void AUTE_tetoPear::Init()
{
	if (maxSpeed == 0)
		maxSpeed = 500;

	if (startHP == 0)
		startHP = 50;

	if (attackDelay == 0)
		attackDelay = 1;

	if (pointsPerKill == 0)
		pointsPerKill = 150;

	EnemyObject->SetStaticMesh(EnemyMesh);
	EnemyObject->SetMaterial(0, EnemyMat);

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = GetInstigator();

	ActiveWeapon = GetWorld()->SpawnActor<AUTWeapon>(ActiveWeaponClass, GetActorLocation(), GetActorRotation(), SpawnParams);
	ActiveWeapon->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);

	ActiveWeapon->bIsPlayerWeapon = false;
}

void AUTE_tetoPear::Attack(FVector targetPosition)
{
	//Shoot
	attackTimer = 0;
	ActiveWeapon->Fire();
}