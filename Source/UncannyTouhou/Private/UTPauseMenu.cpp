// Fill out your copyright notice in the Description page of Project Settings.


#include "UTPauseMenu.h"
#include "UTTitleAudioMenu.h"
#include "Kismet/GameplayStatics.h" 	


void UUTPauseMenu::NativeOnInitialized() {
	Super::NativeOnInitialized();

	AudioButton->OnClicked.AddUniqueDynamic(this, &UUTPauseMenu::GameAudio);
}

void UUTPauseMenu::Open() {
	Super::Open();
	UGameplayStatics::SetGamePaused(GetWorld(), true);
	GetPlayerContext().GetPlayerController()->bShowMouseCursor = true;
}

void UUTPauseMenu::Close() {
	GetPlayerContext().GetPlayerController()->bShowMouseCursor = false;
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	Super::Close();
}

void UUTPauseMenu::PlayGame() {
	//unpause
	Close();
}

void UUTPauseMenu::StopGame() {
	UGameplayStatics::OpenLevel(UUTMenuTemplate::GetWorld(), "TitleScreen");
}

void UUTPauseMenu::GameAudio() {
	AudioMenu->Open();
}

void UUTPauseMenu::SetGameAudioMenu(UUTTitleAudioMenu* menu) {
	AudioMenu = menu;
}