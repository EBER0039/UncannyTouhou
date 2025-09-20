// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UTMenuTemplate.h"
#include "UTTitleScreen.generated.h"

class UUTTitleAudioMenu;

UCLASS(Blueprintable)
class UNCANNYTOUHOU_API UUTTitleScreen : public UUTMenuTemplate
{
	GENERATED_BODY()
	
protected:

	virtual void NativeOnInitialized() override;

	virtual void PlayGame() override;
	virtual void StopGame() override;
	

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButton* AudioButton;

	UPROPERTY(EditDefaultsOnly)
	UUTTitleAudioMenu* AudioMenu;

public:
	UFUNCTION()
	virtual void GameAudio();

	UFUNCTION()
	void SetGameAudioMenu(UUTTitleAudioMenu* menu);
};
