// Fill out your copyright notice in the Description page of Project Settings.


#include "UTProjectileBoomerang.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/Actor.h"


AUTProjectileBoomerang::AUTProjectileBoomerang()
{
    PrimaryActorTick.bCanEverTick = true;
    MaxDistanceBeforeReturn = 1000.f;
    bReturning = false;
    ReturnTarget = nullptr;
    Damage = 5.0f;
}

void AUTProjectileBoomerang::BeginPlay()
{
    Super::BeginPlay();
    InitialSpawnLocation = GetActorLocation();
}

void AUTProjectileBoomerang::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bReturning)
    {
        float DistanceTravelled = FVector::Dist(InitialSpawnLocation, GetActorLocation());
        if (DistanceTravelled >= MaxDistanceBeforeReturn)
        {
            bReturning = true;
        }
    }
    else
    {
        if (ReturnTarget && ProjectileMovement)
        {
            FVector DirectionToTarget = (ReturnTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal();
            ProjectileMovement->Velocity = DirectionToTarget * ProjectileMovement->InitialSpeed;
        }
    }
}