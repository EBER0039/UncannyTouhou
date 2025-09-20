#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "UncannyTouhouCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

class AUTPlayerState;

//DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);
class AUTWeapon;

UCLASS(config = Game)
class AUncannyTouhouCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Slow Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SlowAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Aim Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AimAction;

	/** Pause Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* PauseAction;

	/** Bomb Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* BombAction;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* PlayerObject;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* AimCenter;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* AimDirection;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SwitchWeaponAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AUTWeapon> PrimaryWeaponClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AUTWeapon> SecondaryWeaponClass;

	UPROPERTY(BlueprintReadOnly, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	AUTWeapon* PrimaryWeapon;

	UPROPERTY(BlueprintReadOnly, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	AUTWeapon* SecondaryWeapon;

	// Fonction pour changer d'arme
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void SwitchWeapon();


public:
	AUncannyTouhouCharacter();

protected:
	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for aim input */
	void Aim(const FInputActionValue& Value);

	/** Called for slow input */
	void StartSlowDown();
	void StopSlowDown();

	/** Called for pause input */
	void Pause();

	/** Called for bomb input */
	void Bomb();
			

protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// To add mapping context
	virtual void BeginPlay();

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void OverlappBegin(AActor* OverlappedActor, AActor* OtherActor);

public:

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	UFUNCTION()
	void Die();

	UFUNCTION()
	void Respawn();

	UFUNCTION()
	void AttachWeapon(TSubclassOf<AUTWeapon> weaponClass);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StartFiringWeapon();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StopFiringWeapon();

public:
	UPROPERTY(EditAnywhere)
	AUTPlayerState* currentPlayerState;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TSubclassOf<AUTWeapon> WeaponClass;

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	AUTWeapon* CurrentWeapon;

};
