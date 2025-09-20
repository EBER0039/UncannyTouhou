// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Enemies/UTE_uncannyCat.h"

void AUTE_uncannyCat::Init()
{
	if (maxSpeed == 0)
		maxSpeed = 300;

	if (startHP == 0)
		startHP = 100;

	if (pointsPerKill == 0)
		pointsPerKill = 100;

	EnemyObject->SetStaticMesh(EnemyMesh);
	EnemyObject->SetMaterial(0, EnemyMat);
}

