// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TextRenderComponent.h"
#include "UTPickup.generated.h"

UCLASS()
class UNCANNYTOUHOU_API AUTPickup : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AUTPickup();

protected:

	UPROPERTY(EditAnywhere)
	int buyPrice;

	UPROPERTY(EditAnywhere)
	FColor OrbColor;

	UPROPERTY(EditAnywhere)
	UMaterial* OrbMaterial;

	UPROPERTY(EditAnywhere)
	UMaterial* PlaneMaterial;

	UStaticMeshComponent* OrbMesh;

	UStaticMeshComponent* IconPlane;

	UTextRenderComponent* PriceTag;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	virtual void OverlapBegin(AActor* OverlappedActor, AActor* OtherActor);

	UFUNCTION()
	void SetPrice(int newPrice);
};
