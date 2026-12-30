// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Templates/SubclassOf.h"
#include "CreateCharacterGameMode.generated.h"

class ATenebrousCreature;

/**
 * 
 */
UCLASS()
class TENEBROUS_API ACreateCharacterGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACreateCharacterGameMode();

	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	// Called after the player's pawn has been spawned and possessed. Holds the character still.
	virtual void SetPlayerDefaults(APawn* PlayerPawn) override;

protected:
	virtual void BeginPlay() override;

	// The creature spawned as the default pawn. Takes priority over DefaultPawnClass when set.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<ATenebrousCreature> DefaultCreatureClass;
};
