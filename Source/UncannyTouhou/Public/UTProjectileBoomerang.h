// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UTProjectile.h"
#include "UTProjectileBoomerang.generated.h"

/**
 * 
 */
UCLASS()
class UNCANNYTOUHOU_API AUTProjectileBoomerang : public AUTProjectile
{
	GENERATED_BODY()

public:
	
	AUTProjectileBoomerang();

protected:
    virtual void BeginPlay() override;

public:

    virtual void Tick(float DeltaTime) override;


    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Return")
    float MaxDistanceBeforeReturn;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile|Return")
    bool bReturning;

    FVector InitialSpawnLocation;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Return")
    AActor* ReturnTarget;
};
