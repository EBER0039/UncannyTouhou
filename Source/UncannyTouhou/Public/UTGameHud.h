// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Textblock.h" 	
#include "UTGameHud.generated.h"

class AUTGameState;

UCLASS()
class UNCANNYTOUHOU_API UUTGameHud : public UUserWidget
{
	GENERATED_BODY()
protected:
	
	AUTGameState* gameState;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* Score;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* TotalScore;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* LivesNum;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* BombsNum;

	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


};
