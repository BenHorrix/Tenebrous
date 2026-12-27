#include "MainMenuGameMode.h"
#include "MainMenuWidget.h"
#include "GameFramework/PlayerController.h"

AMainMenuGameMode::AMainMenuGameMode()
{
    DefaultPawnClass = nullptr;
}

void AMainMenuGameMode::BeginPlay()
{
    Super::BeginPlay();

    APlayerController* PlayerController =
        GetWorld()->GetFirstPlayerController();

    if (!PlayerController)
    {
        return;
    }

    MenuWidget = CreateWidget<UMainMenuWidget>(
        PlayerController,
        UMainMenuWidget::StaticClass()
    );

    if (MenuWidget)
    {
        MenuWidget->AddToViewport();

        FInputModeUIOnly InputMode;

        PlayerController->SetInputMode(InputMode);
        PlayerController->SetShowMouseCursor(true);
    }
}