// Fill out your copyright notice in the Description page of Project Settings.


#include "UTPlayerController.h"


void AUTPlayerController::BeginPlay() {
	bShowMouseCursor = false;
	GameOverWidget = CreateWidget<UUTGameOverMenu>(this, GameOverWidgetClass);
	AudioWidget = CreateWidget<UUTTitleAudioMenu>(this, AudioWidgetClass);
	PauseWidget = CreateWidget<UUTPauseMenu>(this, PauseWidgetClass);
	HudWidget = CreateWidget<UUTGameHud>(this, HudWidgetClass);

	if (HudWidget) {
		HudWidget->AddToViewport();
	}

	if (GameOverWidget) {
		GameOverWidget->AddToViewport();
		GameOverWidget->Close();
	}

	//The following sequence helps understand the widget hierarchy

	if (PauseWidget) {
		PauseWidget->AddToViewport();
		if (AudioWidget) {
			AudioWidget->AddToViewport();
			AudioWidget->Close();
			PauseWidget->SetGameAudioMenu(AudioWidget);
		}
		PauseWidget->Close();
	}

}

void AUTPlayerController::UTPause() {
	PauseWidget->Open();
}

void AUTPlayerController::UTGameOver() {
	GameOverWidget->Open();
}