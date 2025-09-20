// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Enemies/UTEnemies.h"
#include "UTProjectile.h"
#include "UT_Others/UTGameState.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AUTEnemies::AUTEnemies()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	OnActorBeginOverlap.AddDynamic(this, &AUTEnemies::OverlappBegin);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = maxSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	EnemyObject = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EnemyBody"));

	EnemyObject->SetStaticMesh(EnemyMesh);
	EnemyObject->SetupAttachment(RootComponent);

	EnemyObject->SetRelativeScale3D(FVector(1.0f, 1.0f, 0.5f));
	EnemyObject->SetRelativeLocation(FVector(0.0f, 0.0f, -67.0f));

	EnemyObject->SetMaterial(0, EnemyMat);


	Init();
}

void AUTEnemies::Init()
{
}

// Called when the game starts or when spawned
void AUTEnemies::BeginPlay()
{
	Super::BeginPlay();

	Init();
	
	currentHP = startHP;
	attackTimer = 0;
}


void AUTEnemies::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	//Ajouter la logique avec les projectiles du joueur
	if (OtherActor->IsA(AUTProjectile::StaticClass()))
	{
		if (Cast<AUTProjectile>(OtherActor)->bIsPlayerProjectile == true)
		{
			TakeDamage(Cast<AUTProjectile>(OtherActor)->Damage);
		}
	}
}


void AUTEnemies::OverlappBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor->IsA(AUTProjectile::StaticClass()))
	{
		if (Cast<AUTProjectile>(OtherActor)->bIsPlayerProjectile == true)
		{
			TakeDamage(Cast<AUTProjectile>(OtherActor)->Damage);
			OtherActor->Destroy();
		}
	}
}

// Called every frame
void AUTEnemies::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	attackTimer += DeltaTime;
}

// Called to bind functionality to input
void AUTEnemies::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AUTEnemies::Attack(FVector targetPosition)
{
}

void AUTEnemies::TakeDamage(float dmgAmount)
{
	currentHP -= dmgAmount;

	if (currentHP <= 0)
	{
		Die();
	}
}

void AUTEnemies::Die()
{
	//Donner les points au gamestate

	Cast<AUTGameState>(GetWorld()->GetGameState())->UTAddScore(pointsPerKill);

	DeathEvent.Broadcast();
	if (ActiveWeapon != nullptr)
	{
		ActiveWeapon->Destroy();
	}
	Destroy();
}
