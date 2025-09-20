// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TextRenderComponent.h"
#include "UTShopTeleporter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FShopTeleportSignature, int, waveDifficulty);

UCLASS()
class UNCANNYTOUHOU_API AUTShopTeleporter : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AUTShopTeleporter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void MyLateBeginPlay();

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void InitText(int waveDifficulty);


public:

	UPROPERTY(EditAnywhere)
	UTextRenderComponent* TpText;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* TpBlock;

	UPROPERTY()
	FShopTeleportSignature PlayerTPEvent;
};
