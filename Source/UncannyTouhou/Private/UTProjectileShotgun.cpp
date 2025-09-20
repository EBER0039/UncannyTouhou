#include "UTProjectileShotgun.h"
#include "Components/SphereComponent.h"

AUTProjectileShotgun::AUTProjectileShotgun()
{
    Damage = 3.f;

    //réduire la taille du projectile
    float CurrentRadius = CollisionComponent->GetUnscaledSphereRadius();
    CollisionComponent->SetSphereRadius(CurrentRadius * 0.5f);

}

void AUTProjectileShotgun::BeginPlay()
{
    Super::BeginPlay();
}
