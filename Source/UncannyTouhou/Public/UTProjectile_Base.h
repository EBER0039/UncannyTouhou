// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "UTProjectile.h"
#include "CoreMinimal.h"
#include "UTProjectile_Base.generated.h"

UCLASS()
class UNCANNYTOUHOU_API AUTProjectile_Base : public AUTProjectile
{
	GENERATED_BODY()
	
public:	
	AUTProjectile_Base();

protected:
	virtual void BeginPlay() override;

public:	
	// Called every frame
	//virtual void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit); override;

};
