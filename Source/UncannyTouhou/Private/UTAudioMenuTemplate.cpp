// Fill out your copyright notice in the Description page of Project Settings.


#include "UTAudioMenuTemplate.h"
#include "Sound/SoundClass.h"

void UUTAudioMenuTemplate::NativeOnInitialized() {
	Super::NativeOnInitialized();

	CloseButton->OnClicked.AddUniqueDynamic(this, &UUTAudioMenuTemplate::Close);
	SfxSlider->OnValueChanged.AddUniqueDynamic(this, &UUTAudioMenuTemplate::SfxVolumeUpdate);
	MusicSlider->OnValueChanged.AddUniqueDynamic(this, &UUTAudioMenuTemplate::MusicVolumeUpdate);
	SfxSlider->SetValue(SfxClass->Properties.Volume);
	MusicSlider->SetValue(MusicClass->Properties.Volume);
}

void UUTAudioMenuTemplate::NativeDestruct() {
	Super::NativeDestruct();
}

void UUTAudioMenuTemplate::SfxVolumeUpdate(float value) {
	SfxClass->Properties.Volume = value;
}

void UUTAudioMenuTemplate::MusicVolumeUpdate(float value) {
	MusicClass->Properties.Volume = value;
}