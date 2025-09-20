#pragma once

#include "CoreMinimal.h"
#include "UTProjectile.h"
#include "UTProjectileShotgun.generated.h"

UCLASS()
class UNCANNYTOUHOU_API AUTProjectileShotgun : public AUTProjectile
{
	GENERATED_BODY()

public:
	AUTProjectileShotgun();

protected:
	virtual void BeginPlay() override;
};
