// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UTToggleableMenu.h"
#include "Components/Slider.h"
#include "UTAudioMenuTemplate.generated.h"

UCLASS()
class UNCANNYTOUHOU_API UUTAudioMenuTemplate : public UUTToggleableMenu
{
	GENERATED_BODY()

protected:


	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	USlider* SfxSlider;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	USlider* MusicSlider;

	UPROPERTY(EditDefaultsOnly)
	USoundClass* MusicClass;

	UPROPERTY(EditDefaultsOnly)
	USoundClass* SfxClass;

	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

public:
	UFUNCTION()
	void SfxVolumeUpdate(float value);
	UFUNCTION()
	void MusicVolumeUpdate(float value);
};
