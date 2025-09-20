// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UTToggleableMenu.h"
#include "Components/Button.h"
#include "UTMenuTemplate.generated.h"

UCLASS(Blueprintable)
class UNCANNYTOUHOU_API UUTMenuTemplate : public UUTToggleableMenu
{
	GENERATED_BODY()

protected:

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButton* PlayButton;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButton* StopButton;

	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION()
	virtual void PlayGame();
	UFUNCTION()
	virtual void StopGame();
};
