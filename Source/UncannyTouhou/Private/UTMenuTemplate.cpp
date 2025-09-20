// Fill out your copyright notice in the Description page of Project Settings.


#include "UTMenuTemplate.h"
#include "Kismet/GameplayStatics.h" 	
#include "Kismet/KismetSystemLibrary.h"

void UUTMenuTemplate::NativeOnInitialized() {
	Super::NativeOnInitialized();

	PlayButton->OnClicked.AddUniqueDynamic(this, &UUTMenuTemplate::PlayGame);
	StopButton->OnClicked.AddUniqueDynamic(this, &UUTMenuTemplate::StopGame);
}

void UUTMenuTemplate::NativeDestruct() {
	Super::NativeDestruct();
}

void UUTMenuTemplate::PlayGame() {

}

void UUTMenuTemplate::StopGame() {
}