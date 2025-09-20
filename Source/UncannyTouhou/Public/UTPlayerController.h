// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "UTGameOverMenu.h"
#include "UTTitleAudioMenu.h"
#include "UTPauseMenu.h"
#include "UTGamehud.h"
#include "UTPlayerController.generated.h"

UCLASS()
class UNCANNYTOUHOU_API AUTPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUTGameOverMenu> GameOverWidgetClass;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUTTitleAudioMenu> AudioWidgetClass;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUTPauseMenu> PauseWidgetClass;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUTGameHud> HudWidgetClass;
	
	UPROPERTY()
	UUTGameOverMenu* GameOverWidget;

	UPROPERTY()
	UUTTitleAudioMenu* AudioWidget;

	UPROPERTY()
	UUTPauseMenu* PauseWidget;

	UPROPERTY()
	UUTGameHud* HudWidget;

	void BeginPlay() override;

public:
	UFUNCTION()
	void UTPause();

	UFUNCTION()
	void UTGameOver();
};
