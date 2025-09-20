// Fill out your copyright notice in the Description page of Project Settings.


#include "UT_Others/UTShopTeleporter.h"
#include "../UncannyTouhouCharacter.h"
#include "UT_Others/UTGameState.h"

// Sets default values
AUTShopTeleporter::AUTShopTeleporter()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	TpBlock = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cylinder"));
	UStaticMesh* cubeMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'")).Object;
	TpBlock->SetStaticMesh(cubeMesh);

	RootComponent = TpBlock;

	TpText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TpText"));
	TpText->SetupAttachment(RootComponent);

	TpBlock->OnComponentHit.AddDynamic(this, &AUTShopTeleporter::OnHit);
}

// Called when the game starts or when spawned
void AUTShopTeleporter::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle UnusedHandle;
	GetWorldTimerManager().SetTimer(UnusedHandle, this, &AUTShopTeleporter::MyLateBeginPlay, 0.1, false);
}

void AUTShopTeleporter::MyLateBeginPlay()
{
	AUTGameState* currentGameState;
	currentGameState = Cast<AUTGameState>(GetWorld()->GetGameState());
	currentGameState->WaveManager->SetShopTP(this);
	currentGameState->WaveManager->WinEvent.AddDynamic(this, &AUTShopTeleporter::InitText);
}

// Called every frame
void AUTShopTeleporter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AUTShopTeleporter::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	//Ajouter la logique avec le joueur
	if (OtherActor->IsA(AUncannyTouhouCharacter::StaticClass()))
	{
		AUTGameState* currentGameState;
		currentGameState = Cast<AUTGameState>(GetWorld()->GetGameState());

		if (currentGameState->waveDifficulty % 5 != 0)
			currentGameState->UTTeleport(currentGameState->ArenaPosition);
		else
			currentGameState->UTTeleport(currentGameState->BossPosition);

		PlayerTPEvent.Broadcast(currentGameState->waveDifficulty);
	}
}

void AUTShopTeleporter::InitText(int waveDifficulty)
{
	UE_LOG(LogTemp, Warning, TEXT("Wave: %d"), waveDifficulty);

	if (waveDifficulty % 5 == 0) {

		TpText->SetText(FText::FromString("BOSS"));
	}
	else {

		TpText->SetText(FText::FromString("Wave " + FString::FromInt(waveDifficulty)));
	}
}
