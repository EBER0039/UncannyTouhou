// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UTWeapon.h"
#include "UTEnemies.generated.h"

DECLARE_EVENT(AUTEnemies, EnemyDeath)

UCLASS()
class UNCANNYTOUHOU_API AUTEnemies : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AUTEnemies();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void Init();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintCallable)
	virtual void Attack(FVector targetPosition);

	virtual void TakeDamage(float dmgAmount);
	virtual void Die();

	UFUNCTION()
	virtual void OverlappBegin(AActor* OverlappedActor, AActor* OtherActor);

	EnemyDeath DeathEvent;

public:

	UPROPERTY(EditAnywhere)
	TSubclassOf<AUTWeapon> ActiveWeaponClass;

	UPROPERTY(EditAnywhere)
	AUTWeapon* ActiveWeapon;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* EnemyObject; 

	UPROPERTY(EditAnywhere)
	UStaticMesh* EnemyMesh;

	UPROPERTY(EditAnywhere)
	UMaterial* EnemyMat;

	UPROPERTY(EditAnywhere)
	float startHP;
	float currentHP;

	UPROPERTY(EditAnywhere)
	float maxSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float attackDelay;
	UPROPERTY(BlueprintReadOnly)
	float attackTimer;

	UPROPERTY(EditAnywhere)
	int pointsPerKill;
};
