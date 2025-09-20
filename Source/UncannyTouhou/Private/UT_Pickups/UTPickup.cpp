// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Pickups/UTPickup.h"
#include "UT_Pickups/UTPickupEffect.h"
#include "UT_Others/UTGameState.h"

// Sets default values
AUTPickup::AUTPickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true; 
	buyPrice = 0;
	OnActorBeginOverlap.AddUniqueDynamic(this, &ThisClass::OverlapBegin);
}

// Called when the game starts or when spawned
void AUTPickup::BeginPlay()
{
	Super::BeginPlay();

	UMaterialInstanceDynamic* DynOrbMaterial = UMaterialInstanceDynamic::Create(OrbMaterial, this);
	DynOrbMaterial->SetVectorParameterValue("colors", OrbColor);
	OrbMesh = Cast<UStaticMeshComponent>(GetDefaultSubobjectByName(TEXT("BodySphere")));
	if (OrbMesh != NULL) {
		OrbMesh->SetMaterial(0, DynOrbMaterial);
	}
	
	IconPlane = Cast<UStaticMeshComponent>(GetDefaultSubobjectByName(TEXT("IconPlane")));
	if (IconPlane != NULL) {
		IconPlane->SetMaterial(0, PlaneMaterial);
	}

	PriceTag = Cast<UTextRenderComponent>(GetDefaultSubobjectByName(TEXT("PriceTag")));
	if (PriceTag != NULL) {

		if (buyPrice == 0) {

			PriceTag->SetText(FText::FromString(""));
		}
		else {

			PriceTag->SetText(FText::FromString(FString::FromInt(buyPrice)));
		}
	}

	FRotator lookup = FRotator(-90, 0, 0);

	SetActorRotation(lookup);

	FVector moveup = FVector(0, 0, 100);

	AddActorWorldOffset(moveup);

}

// Called every frame
void AUTPickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	/*
	FRotator spinner = FRotator(0.f, 0.f, 0.2f * DeltaTime) + GetActorRotation();

	OrbMesh->SetRelativeRotation(spinner + GetActorRotation());*/
}

void AUTPickup::OverlapBegin(AActor* OverlappedActor, AActor* OtherActor) {
	
	AUTGameState* gState = Cast<AUTGameState>(GetWorld()->GetGameState());

	//if player can buy it
	if (gState->currentScore >= buyPrice) {

		//make listy of all pickupeffects and Apply() all of them

		TArray<UActorComponent*> ComponentArray;
		GetComponents(ComponentArray);

		UUTPickupEffect* tempEffect;

		for (int i = 0; i < ComponentArray.Num(); i++) {
			tempEffect = Cast<UUTPickupEffect>(ComponentArray[i]);

			if (tempEffect) {
				tempEffect->Apply();
			}
		}

		gState->UTRemoveScore(buyPrice);

		Destroy();
	}
}

void AUTPickup::SetPrice(int newPrice) {
	buyPrice = newPrice;
	PriceTag->SetText(FText::FromString(FString::FromInt(buyPrice)));
}