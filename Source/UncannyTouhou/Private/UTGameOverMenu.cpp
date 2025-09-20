// Fill out your copyright notice in the Description page of Project Settings.


#include "UTGameOverMenu.h"
#include "Kismet/GameplayStatics.h" 	

void UUTGameOverMenu::Open() {
	Super::Open();
	UGameplayStatics::SetGamePaused(GetWorld(), true);
	GetPlayerContext().GetPlayerController()->bShowMouseCursor = true;
}

void UUTGameOverMenu::Close() {
	GetPlayerContext().GetPlayerController()->bShowMouseCursor = false;
	Super::Close();
}


void UUTGameOverMenu::PlayGame() {
	UGameplayStatics::OpenLevel(UUTMenuTemplate::GetWorld(), "ThirdPersonMap");
}

void UUTGameOverMenu::StopGame() {
	UGameplayStatics::OpenLevel(UUTMenuTemplate::GetWorld(), "TitleScreen");
}