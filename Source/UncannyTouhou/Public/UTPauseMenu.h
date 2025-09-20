// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UTMenuTemplate.h"
#include "UTPauseMenu.generated.h"

class UUTTitleAudioMenu;

UCLASS()
class UNCANNYTOUHOU_API UUTPauseMenu : public UUTMenuTemplate
{
	GENERATED_BODY()
protected:

	virtual void NativeOnInitialized() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButton* AudioButton;

	UPROPERTY(EditDefaultsOnly)
	UUTTitleAudioMenu* AudioMenu;

public:

	void Open() override;
	void Close() override;

	void PlayGame() override;
	void StopGame() override;

	UFUNCTION()
	virtual void GameAudio();

	UFUNCTION()
	void SetGameAudioMenu(UUTTitleAudioMenu* menu);
};
