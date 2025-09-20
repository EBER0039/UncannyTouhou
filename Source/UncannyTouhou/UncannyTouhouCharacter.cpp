#include "UncannyTouhouCharacter.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UTProjectile.h"
#include "UTWeapon.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "UTPlayerController.h"
#include "Public/UT_Enemies/UTEnemies.h"
#include "UTProjectile.h"
#include "UTWeapon_Base.h"
#include "Public/UT_Others/UTGameState.h"
#include "Public/UT_Others/UTPlayerState.h"
#include "UTWeaponShotgun.h"

//DEFINE_LOG_CATEGORY(LogTemplateCharacter);


//AUncannyTouhouCharacter

AUncannyTouhouCharacter::AUncannyTouhouCharacter()
{

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	GetCapsuleComponent()->OnComponentHit.AddDynamic(this, &AUncannyTouhouCharacter::OnHit);
	OnActorBeginOverlap.AddDynamic(this, &AUncannyTouhouCharacter::OverlappBegin);
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; 
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); 
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	PlayerObject = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cylinder"));
	UStaticMesh* cylinderMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(TEXT("StaticMesh'/Engine/BasicShapes/Cylinder.Cylinder'")).Object;
	PlayerObject->SetStaticMesh(cylinderMesh);
	PlayerObject->SetupAttachment(RootComponent);

	AimCenter = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AimCenter"));
	AimCenter->SetupAttachment(FollowCamera);

	AimDirection = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AimDirection"));
	UStaticMesh* cubeMesh = ConstructorHelpers::FObjectFinder<UStaticMesh>(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'")).Object;
	AimDirection->SetStaticMesh(cubeMesh);
	AimDirection->SetupAttachment(AimCenter);

	PrimaryActorTick.bCanEverTick = true;
}

void AUncannyTouhouCharacter::BeginPlay()
{
	Super::BeginPlay();

	currentPlayerState = Cast<AUTPlayerState>(GetPlayerState());

	// Spawner l'arme principale
	if (PrimaryWeaponClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();

		PrimaryWeapon = GetWorld()->SpawnActor<AUTWeapon>(PrimaryWeaponClass, GetActorLocation(), GetActorRotation(), SpawnParams);
		if (PrimaryWeapon)
		{
			PrimaryWeapon->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
			PrimaryWeapon->bIsPlayerWeapon = true;
		}
	}

	// Par défaut, CurrentWeapon est l'arme principale
	CurrentWeapon = PrimaryWeapon;
}

void AUncannyTouhouCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	if (currentPlayerState->isAlive == false && currentPlayerState->isRespawnable)
	{
		Respawn();
		//StartShooting();
	}
}

void AUncannyTouhouCharacter::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	//Ajouter la logique avec les projectiles ennemis
	if (OtherActor->IsA(AUTEnemies::StaticClass()))
	{
		Die();
	}
}

void AUncannyTouhouCharacter::OverlappBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor->IsA(AUTProjectile::StaticClass()))
	{
		if (Cast<AUTProjectile>(OtherActor)->bIsPlayerProjectile == false)
		{
			Die();
		}
		else if (Cast<AUTProjectile>(OtherActor)->bIsPlayerProjectile == true)
		{
			OtherActor->Destroy();
		}
	}
}

//input

void AUncannyTouhouCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Ajout du contexte de mapping d'input
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Slowing
		EnhancedInputComponent->BindAction(SlowAction, ETriggerEvent::Started, this, &AUncannyTouhouCharacter::StartSlowDown);
		EnhancedInputComponent->BindAction(SlowAction, ETriggerEvent::Completed, this, &AUncannyTouhouCharacter::StopSlowDown);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AUncannyTouhouCharacter::Move);

		// Aiming
		//EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AUncannyTouhouCharacter::StartFiringWeapon);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Triggered, this, &AUncannyTouhouCharacter::Aim);
		//EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &AUncannyTouhouCharacter::StopFiringWeapon);


		// Pausing
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Triggered, this, &AUncannyTouhouCharacter::Pause);

		// Bombing
		EnhancedInputComponent->BindAction(BombAction, ETriggerEvent::Triggered, this, &AUncannyTouhouCharacter::Bomb);

		EnhancedInputComponent->BindAction(	SwitchWeaponAction, ETriggerEvent::Started, this, &AUncannyTouhouCharacter::SwitchWeapon);
	}
	else
	{
		//UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component!"), *GetNameSafe(this));
	}
}

void AUncannyTouhouCharacter::Move(const FInputActionValue& Value)
{
	if (currentPlayerState->isAlive)
	{
		FVector2D MovementVector = Value.Get<FVector2D>();

		if (Controller != nullptr)
		{
			const FRotator Rotation = Controller->GetControlRotation();
			const FRotator YawRotation(0, Rotation.Yaw, 0);
			const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
			const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

			AddMovementInput(ForwardDirection, MovementVector.Y);
			AddMovementInput(RightDirection, MovementVector.X);
		}
	}
}

void AUncannyTouhouCharacter::Aim(const FInputActionValue& Value)
{
	if (currentPlayerState->isAlive)
	{
		FVector2D LookAxisVector = Value.Get<FVector2D>();

		if (Controller != nullptr)
		{
			float radAngle = atan2(LookAxisVector.X, -LookAxisVector.Y);
			float degAngle = FMath::RadiansToDegrees(radAngle);

			FRotator newRotation = FRotator(0.0f, 0.0f, degAngle);

			AimCenter->SetRelativeRotation(newRotation);

			FVector SpawnLocation = AimDirection->GetComponentLocation() + AimDirection->GetRightVector() * 50.f;
			FRotator SpawnRotation = FRotationMatrix::MakeFromX(AimDirection->GetRightVector()).Rotator();

			if (CurrentWeapon && CurrentWeapon->IsA(AUTWeaponShotgun::StaticClass()))
			{
				AUTWeaponShotgun* Shotgun = Cast<AUTWeaponShotgun>(CurrentWeapon);
				if (Shotgun)
				{
					Shotgun->FireAt(SpawnLocation, SpawnRotation);
				}
			}
			else if (CurrentWeapon)
			{
				CurrentWeapon->FireAt(SpawnLocation, SpawnRotation);
			}
			/*if (CurrentWeapon)
			{

				CurrentWeapon->FireAt(SpawnLocation, SpawnRotation);
			}*/
		}
	}
}

void AUncannyTouhouCharacter::StartSlowDown()
{
	GetCharacterMovement()->MaxWalkSpeed /= 2;
}

void AUncannyTouhouCharacter::StopSlowDown()
{
	GetCharacterMovement()->MaxWalkSpeed *= 2;
}

void AUncannyTouhouCharacter::Pause()
{
	currentPlayerState->playerController->UTPause();
}

void AUncannyTouhouCharacter::Bomb()
{
	//Seulement si isAlive
}

void AUncannyTouhouCharacter::Die()
{
	if (currentPlayerState->Die())
		GetCapsuleComponent()->SetVisibility(false, true);
	else
		UE_LOG(LogTemp, Warning, TEXT("J'ai des IFrames :P"));
}

void AUncannyTouhouCharacter::Respawn()
{
	currentPlayerState->Respawn();
	GetCapsuleComponent()->SetVisibility(true, true);
	GetCapsuleComponent()->SetWorldLocation(FVector(1500.0f, 1700.0f, 96.0f));
}

void AUncannyTouhouCharacter::StartFiringWeapon()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StartFiring();
	}
}

void AUncannyTouhouCharacter::StopFiringWeapon()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFiring();
	}
}


void AUncannyTouhouCharacter::SwitchWeapon()
{
	// Vérifiez que les deux armes existent
	if (PrimaryWeapon && SecondaryWeapon)
	{
		if (CurrentWeapon == PrimaryWeapon)
		{
			// Masquer l'arme principale et afficher l'arme secondaire
			PrimaryWeapon->SetActorHiddenInGame(true);
			SecondaryWeapon->SetActorHiddenInGame(false);
			CurrentWeapon = SecondaryWeapon;
			UE_LOG(LogTemp, Warning, TEXT("SwitchWeapon: Arme secondaire active"));
		}
		else
		{
			// Masquer l'arme secondaire et afficher l'arme principale
			SecondaryWeapon->SetActorHiddenInGame(true);
			PrimaryWeapon->SetActorHiddenInGame(false);
			CurrentWeapon = PrimaryWeapon;
			UE_LOG(LogTemp, Warning, TEXT("SwitchWeapon: Arme principale active"));
		}
	}
}

void AUncannyTouhouCharacter::AttachWeapon(TSubclassOf<AUTWeapon> weaponClass)
{
	UE_LOG(LogTemp, Warning, TEXT("Je m'attache de partout"));
	if (SecondaryWeaponClass == nullptr || SecondaryWeapon == CurrentWeapon)
	{
		UE_LOG(LogTemp, Warning, TEXT("Deuxieme arme"));
		SecondaryWeaponClass = weaponClass;

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();

		if (SecondaryWeapon != nullptr)
			SecondaryWeapon->Destroy();

		SecondaryWeapon = GetWorld()->SpawnActor<AUTWeapon>(SecondaryWeaponClass, GetActorLocation(), GetActorRotation(), SpawnParams);
		if (SecondaryWeapon)
		{
			SecondaryWeapon->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
			SecondaryWeapon->bIsPlayerWeapon = true;
		}
	}

	else if (PrimaryWeapon == CurrentWeapon)
	{
		UE_LOG(LogTemp, Warning, TEXT("Premiere arme"));
		PrimaryWeaponClass = weaponClass;

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();

		PrimaryWeapon->Destroy();

		PrimaryWeapon = GetWorld()->SpawnActor<AUTWeapon>(PrimaryWeaponClass, GetActorLocation(), GetActorRotation(), SpawnParams);
		if (PrimaryWeapon)
		{
			PrimaryWeapon->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
			PrimaryWeapon->bIsPlayerWeapon = true;
		}
	}
}


