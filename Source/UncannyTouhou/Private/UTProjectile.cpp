#include "UTProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"

AUTProjectile::AUTProjectile()
{
 	PrimaryActorTick.bCanEverTick = false;

	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	CollisionComponent->InitSphereRadius(5.0f);
	CollisionComponent->SetCollisionProfileName(TEXT("Projectile"));
    //CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = CollisionComponent;

    CollisionComponent->OnComponentHit.AddDynamic(this, &AUTProjectile::OnHit);

    //config du composant de mouvement du projectile
    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->UpdatedComponent = CollisionComponent;
    ProjectileMovement->InitialSpeed = 3000.f;
    ProjectileMovement->MaxSpeed = 3000.f;
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->bShouldBounce = false; //activez ou désactivez le rebond 

    Damage = 5.0f;
    bIsPlayerProjectile = true;
    bShouldBounce = false;
    InitialLifeSpan = 3.0f;
}

void AUTProjectile::BeginPlay()
{
	Super::BeginPlay();
    if (ProjectileMovement) 
    {
        ProjectileMovement->Activate();
    }
}

void AUTProjectile::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    //vérifie le projectile n'entre pas en collision avec lui-même
    if (OtherActor && OtherActor != this)
    {
        //ajouter des dégâts, effet ou autres ?

        Destroy();
    }
}

