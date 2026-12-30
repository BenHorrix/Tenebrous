// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MainMenuWidget.h"
#include "MainMenuGameMode.generated.h"

/**
 * 
 */
UCLASS()
class TENEBROUS_API AMainMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AMainMenuGameMode();

protected:
	virtual void BeginPlay() override;

protected:


private:
	UPROPERTY()
	TObjectPtr<UMainMenuWidget> MenuWidget;
};
