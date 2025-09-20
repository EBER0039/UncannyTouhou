// Fill out your copyright notice in the Description page of Project Settings.


#include "UTTitleScreen.h"
#include "Kismet/GameplayStatics.h" 	
#include "UTTitleAudioMenu.h"
#include "Kismet/KismetSystemLibrary.h"


void UUTTitleScreen::NativeOnInitialized() {
	Super::NativeOnInitialized();

	AudioButton->OnClicked.AddUniqueDynamic(this, &UUTTitleScreen::GameAudio);
}

void UUTTitleScreen::PlayGame() {
	UGameplayStatics::OpenLevel(UUTMenuTemplate::GetWorld(), "ThirdPersonMap");
}

void UUTTitleScreen::StopGame() {
	UKismetSystemLibrary::QuitGame(this, UUTMenuTemplate::GetPlayerContext().GetPlayerController(), EQuitPreference::Quit, false);
}

void UUTTitleScreen::GameAudio() {
	AudioMenu->Open();
}

void UUTTitleScreen::SetGameAudioMenu(UUTTitleAudioMenu* menu) {
	AudioMenu = menu;
}