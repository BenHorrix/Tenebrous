// Fill out your copyright notice in the Description page of Project Settings.


#include "CreateCharacterGameMode.h"
#include "TenebrousCreature.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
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

void ACreateCharacterGameMode::SetPlayerDefaults(APawn* PlayerPawn)
{
    Super::SetPlayerDefaults(PlayerPawn);

    // Possession resets the movement mode, so this has to happen afterwards.
    const ACharacter* PlayerCharacter = Cast<ACharacter>(PlayerPawn);

    if (!PlayerCharacter)
    {
        return;
    }

    // A simulating capsule is moved by the physics engine, which ignores the movement component.
    if (UCapsuleComponent* Capsule = PlayerCharacter->GetCapsuleComponent())
    {
        Capsule->SetSimulatePhysics(false);
    }

    if (UCharacterMovementComponent* Movement = PlayerCharacter->GetCharacterMovement())
    {
        Movement->GravityScale = 0.0f;
        Movement->DisableMovement();
    }

    if (USkeletalMeshComponent* mesh = PlayerCharacter->GetMesh())
    {
        mesh->SetSimulatePhysics(false);
        mesh->SetEnableGravity(false);
    }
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