// Fill out your copyright notice in the Description page of Project Settings.


#include "UTTitleScreenPlayer.h"

void AUTTitleScreenPlayer::BeginPlay() {
	bShowMouseCursor = true;
	titleWidget = CreateWidget<UUTTitleScreen>(this, TitleWidgetClass);
	titleAudioWidget = CreateWidget<UUTTitleAudioMenu>(this, TitleAudioWidgetClass);

	if (titleWidget) {
		titleWidget->AddToViewport();
		if (titleAudioWidget) {
			titleWidget->SetGameAudioMenu(titleAudioWidget);
			titleAudioWidget->AddToViewport();
			titleAudioWidget->Close();
		}
	}

	if (music) {
		ClientPlaySound(music);
	}
}