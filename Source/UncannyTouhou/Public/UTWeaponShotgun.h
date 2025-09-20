// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UTWeapon.h"
#include "UTWeaponShotgun.generated.h"

UCLASS()
class UNCANNYTOUHOU_API AUTWeaponShotgun : public AUTWeapon
{
    GENERATED_BODY()

public:
    AUTWeaponShotgun();

    //nombre de balles tirés par coup 
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shotgun")
    int32 PelletCount;

    //écart entre chaque balle
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shotgun")
    float SpreadAngle;

    virtual void FireAt(FVector SpawnLocation, FRotator SpawnRotation) override;
};