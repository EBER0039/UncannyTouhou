// Fill out your copyright notice in the Description page of Project Settings.


#include "UTWeapon.h"
#include "UTProjectile.h"
#include "Engine/World.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/ArrowComponent.h"
#include "UTProjectileBoomerang.h"

#include "TimerManager.h"

AUTWeapon::AUTWeapon()
{
	PrimaryActorTick.bCanEverTick = false;
	FireRate = 1.f;
    LastFireTime = 0.f;
	ProjectileSpeed = 1000.f;
	bIsPlayerWeapon = true;

    /*MuzzleArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("MuzzleArrow"));
    MuzzleArrow->SetupAttachment(RootComponent);*/
}

void AUTWeapon::BeginPlay()
{
	Super::BeginPlay();
	
}
void AUTWeapon::Fire()
{
    if (ProjectileClass)
    {
        FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 100.0f;
        FRotator SpawnRotation = GetActorRotation();

        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this;
        SpawnParams.Instigator = GetInstigator();

        AUTProjectile* NewProjectile = GetWorld()->SpawnActor<AUTProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);
        if (NewProjectile)
        {
            if (NewProjectile->ProjectileMovement)
            {
                NewProjectile->ProjectileMovement->InitialSpeed = ProjectileSpeed;
                NewProjectile->ProjectileMovement->MaxSpeed = ProjectileSpeed;
            }
            //marque le projectile en fonction de l'appartenance de l'arme
            NewProjectile->bIsPlayerProjectile = bIsPlayerWeapon;
        }
    }
}
void AUTWeapon::FireAt(FVector SpawnLocation, FRotator SpawnRotation)
{
    if (ProjectileClass)
    {
        float CurrentTime = GetWorld()->GetTimeSeconds();
        if (CurrentTime - LastFireTime >= FireRate)
        {
            LastFireTime = CurrentTime;
            FActorSpawnParameters SpawnParams;
            SpawnParams.Owner = this;
            SpawnParams.Instigator = GetInstigator();

            AUTProjectile* NewProjectile = GetWorld()->SpawnActor<AUTProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);
            if (NewProjectile)
            {
                if (NewProjectile->ProjectileMovement)
                {
                    NewProjectile->ProjectileMovement->InitialSpeed = ProjectileSpeed;
                    NewProjectile->ProjectileMovement->MaxSpeed = ProjectileSpeed;
                }
                NewProjectile->bIsPlayerProjectile = bIsPlayerWeapon;

                AUTProjectileBoomerang* RetProj = Cast<AUTProjectileBoomerang>(NewProjectile);
                if (RetProj && GetOwner())
                {
                    RetProj->ReturnTarget = GetOwner();
                }
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("SpawnFailed"));
            }
        }
        
    }
}
void AUTWeapon::StartFiring()
{
    GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AUTWeapon::Fire, FireRate, true);
}

void AUTWeapon::StopFiring()
{
    GetWorldTimerManager().ClearTimer(FireTimerHandle);
}


//void AUTWeapon::Fire()
//{
//
//    //UE_LOG(LogTemp, Warning, TEXT("AUTWeapon::Fire() appelé."));
//    if (ProjectileClass)
//    {
//        FVector SpawnLocation = MuzzleArrow ? MuzzleArrow->GetComponentLocation() : (GetActorLocation() + GetActorForwardVector() * 100.0f);
//        FRotator SpawnRotation = MuzzleArrow ? MuzzleArrow->GetComponentRotation() : GetActorRotation();
//
//        FActorSpawnParameters SpawnParams;
//        SpawnParams.Owner = this;
//        SpawnParams.Instigator = GetInstigator();
//
//        AUTProjectile* NewProjectile = GetWorld()->SpawnActor<AUTProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);
//        if (NewProjectile)
//        {
//            if (NewProjectile->ProjectileMovement)
//            {
//                NewProjectile->ProjectileMovement->InitialSpeed = ProjectileSpeed;
//                NewProjectile->ProjectileMovement->MaxSpeed = ProjectileSpeed;
//            }
//            NewProjectile->bIsPlayerProjectile = bIsPlayerWeapon;
//            UE_LOG(LogTemp, Warning, TEXT("Projectile spawné à %s"), *SpawnLocation.ToString());
//        }
//        else
//        {
//            UE_LOG(LogTemp, Error, TEXT("Echec du spawn du projectile."));
//        }
//    }
//    else
//    {
//        UE_LOG(LogTemp, Error, TEXT("ProjectileClass non assigné dans l'arme."));
//    }
//}

