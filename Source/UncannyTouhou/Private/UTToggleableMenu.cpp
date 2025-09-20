// Fill out your copyright notice in the Description page of Project Settings.


#include "UTToggleableMenu.h"

void UUTToggleableMenu::NativeOnInitialized() {
	if (CloseButton != NULL) {
		CloseButton->OnClicked.AddUniqueDynamic(this, &UUTToggleableMenu::Close);
	}
}

void UUTToggleableMenu::Close() {
	SetVisibility(ESlateVisibility::Collapsed);
}

void UUTToggleableMenu::Open() {
	SetVisibility(ESlateVisibility::Visible);
}