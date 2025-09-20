// Fill out your copyright notice in the Description page of Project Settings.


#include "UTGameHud.h"

#include "UT_Others/UTGameState.h"

void UUTGameHud::NativeOnInitialized() {
	gameState = Cast<AUTGameState>(GetWorld()->GetGameState());
}

void UUTGameHud::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    UUserWidget::NativeTick(MyGeometry, InDeltaTime);

    Score->SetText(FText::FromString(FString::FromInt(gameState->currentScore)));
    TotalScore->SetText(FText::FromString(FString::FromInt(gameState->totalScore)));
    LivesNum->SetText(FText::FromString(FString::FromInt(gameState->lifeCounter)));
    BombsNum->SetText(FText::FromString(FString::FromInt(gameState->bombCounter)));
    // Your Stuff Goes Here
}