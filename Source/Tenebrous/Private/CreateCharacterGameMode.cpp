// Fill out your copyright notice in the Description page of Project Settings.


#include "CreateCharacterGameMode.h"

ACreateCharacterGameMode::ACreateCharacterGameMode()
{
    DefaultPawnClass = nullptr;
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