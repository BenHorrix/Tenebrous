// Fill out your copyright notice in the Description page of Project Settings.


#include "CreateCharacterGameMode.h"
#include "TenebrousCreature.h"
#include "UObject/ConstructorHelpers.h"

ACreateCharacterGameMode::ACreateCharacterGameMode()
{
    DefaultPawnClass = nullptr;

    static ConstructorHelpers::FClassFinder<ATenebrousCreature> PlayerCreatureClass(
        TEXT("/Game/Blueprints/BP_TenebrousPlayer")
    );

    DefaultCreatureClass = PlayerCreatureClass.Class;
}

UClass* ACreateCharacterGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
    if (DefaultCreatureClass)
    {
        return DefaultCreatureClass;
    }

    return Super::GetDefaultPawnClassForController_Implementation(InController);
}

void ACreateCharacterGameMode::BeginPlay()
{
    Super::BeginPlay();

    APlayerController* PlayerController =
        GetWorld()->GetFirstPlayerController();

    if (!PlayerController)
    {
        return;
    }
}