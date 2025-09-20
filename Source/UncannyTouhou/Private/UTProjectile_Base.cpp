// Fill out your copyright notice in the Description page of Project Settings.


#include "UTProjectile_Base.h"

AUTProjectile_Base::AUTProjectile_Base()
{
	Damage = 10.f;
	bShouldBounce = false;


}

void AUTProjectile_Base::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
//void AUTProjectile_Base::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
//{
//	//Super::OnHit(HitComponent, OtherActor, OtherComp, NormalImpulse, Hit);
//
//}

