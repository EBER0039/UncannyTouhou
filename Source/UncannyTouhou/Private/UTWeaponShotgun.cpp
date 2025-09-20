#include "UTWeaponShotgun.h"
#include "UTProjectileShotgun.h" // On utilise ici le projectile shotgun
#include "Engine/World.h"
#include "GameFramework/ProjectileMovementComponent.h"

AUTWeaponShotgun::AUTWeaponShotgun()
{
    FireRate = 1.0f;
    ProjectileSpeed = 1500.f;
    bIsPlayerWeapon = true;

    PelletCount = 9;
    SpreadAngle = 1.5f;

    ProjectileClass = AUTProjectileShotgun::StaticClass();

    //cooldown
    LastFireTime = 0.f;
}

void AUTWeaponShotgun::FireAt(FVector SpawnLocation, FRotator SpawnRotation)
{
    //cooldown
    float CurrentTime = GetWorld()->GetTimeSeconds();
    if (CurrentTime - LastFireTime < FireRate)
    {
        return;
    }
    LastFireTime = CurrentTime;

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;
    SpawnParams.Instigator = GetInstigator();
    FVector BaseLocation = SpawnLocation + SpawnRotation.Vector();

    int32 HalfCount = PelletCount / 2;
    for (int32 i = -HalfCount; i <= HalfCount; i++)
    {
        float AngleOffset = i * SpreadAngle;
        FRotator PelletRotation = SpawnRotation;
        PelletRotation.Yaw += AngleOffset;

        FVector LateralOffset = SpawnRotation.RotateVector(FVector(0.f, i * 10.f, 0.f));
        FVector PelletSpawnLocation = BaseLocation + LateralOffset;

        AUTProjectile* NewProjectile = GetWorld()->SpawnActor<AUTProjectile>(ProjectileClass, PelletSpawnLocation, PelletRotation, SpawnParams);
        if (NewProjectile)
        {
            if (NewProjectile->ProjectileMovement)
            {
                NewProjectile->ProjectileMovement->InitialSpeed = ProjectileSpeed;
                NewProjectile->ProjectileMovement->MaxSpeed = ProjectileSpeed;
            }
            NewProjectile->bIsPlayerProjectile = bIsPlayerWeapon;
        }
    }
}
