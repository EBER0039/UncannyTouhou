// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "UTTitleScreen.h"
#include "UTTitleAudioMenu.h"
#include "UTTitleScreenPlayer.generated.h"

UCLASS()
class UNCANNYTOUHOU_API AUTTitleScreenPlayer : public APlayerController
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUTTitleScreen> TitleWidgetClass;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUTTitleAudioMenu> TitleAudioWidgetClass;

	UPROPERTY()
	UUTTitleScreen* titleWidget;

	UPROPERTY()
	UUTTitleAudioMenu* titleAudioWidget;

	UPROPERTY(EditAnywhere)
	USoundWave* music;

	void BeginPlay() override;

};
