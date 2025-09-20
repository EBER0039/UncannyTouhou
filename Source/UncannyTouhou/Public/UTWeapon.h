// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UTWeapon.generated.h"

class AUTProjectile;
class UArrowComponent;

UCLASS(BluePrintable)
class UNCANNYTOUHOU_API AUTWeapon : public AActor
{
	GENERATED_BODY()
	
public:
	AUTWeapon();

protected:
    virtual void BeginPlay() override;

public:
    /* cadence de tir*/
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
    float FireRate;

    //temps (en secondes) du dernier tir
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
    float LastFireTime;

    /* vitesse du projectile */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
    float ProjectileSpeed;

    /* classe de projectile à utiliser */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
    TSubclassOf<AUTProjectile> ProjectileClass;

    /* booléen indiquant si l'arme appartient au joueur */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
    bool bIsPlayerWeapon;

    /*UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
    UArrowComponent* MuzzleArrow;*/

    /* fonction qui tire le projectile */
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void Fire();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void FireAt(FVector SpawnLocation, FRotator SpawnRotation);

    UPROPERTY()
    FTimerHandle FireTimerHandle;

    
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void StartFiring();

    
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void StopFiring();
};
