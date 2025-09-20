// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UTMenuTemplate.h"
#include "UTGameOverMenu.generated.h"

/**
 * 
 */
UCLASS()
class UNCANNYTOUHOU_API UUTGameOverMenu : public UUTMenuTemplate
{
	GENERATED_BODY()
	

public:

	void Open() override;
	void Close() override;


	void PlayGame() override;

	void StopGame() override;
};
