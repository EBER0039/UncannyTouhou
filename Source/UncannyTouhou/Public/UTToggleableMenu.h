// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "Blueprint/UserWidget.h"
#include "UTToggleableMenu.generated.h"

/**
 * 
 */
UCLASS()
class UNCANNYTOUHOU_API UUTToggleableMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UButton* CloseButton;

	virtual void NativeOnInitialized() override;

public:
	UFUNCTION()
	virtual void Open();
	UFUNCTION()
	virtual void Close();
};
