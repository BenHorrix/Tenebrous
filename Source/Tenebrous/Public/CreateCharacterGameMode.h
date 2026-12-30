// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CreateCharacterGameMode.generated.h"

/**
 * 
 */
UCLASS()
class TENEBROUS_API ACreateCharacterGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACreateCharacterGameMode();

protected:
	virtual void BeginPlay() override;
};
