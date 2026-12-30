#include "MainMenuWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

TSharedRef<SWidget> UMainMenuWidget::RebuildWidget()
{
    if (WidgetTree && !WidgetTree->RootWidget)
    {
        // Create the root canvas.
        UCanvasPanel* Canvas =
            WidgetTree->ConstructWidget<UCanvasPanel>(
                UCanvasPanel::StaticClass(),
                TEXT("RootCanvas")
            );

        WidgetTree->RootWidget = Canvas;

		UBorder* border = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Border"));
		border->SetBrushColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.5f));

        // Create a vertical container for the menu.
        UVerticalBox* Menu =
            WidgetTree->ConstructWidget<UVerticalBox>(
                UVerticalBox::StaticClass(),
                TEXT("Menu")
            );

        border->SetContent(Menu);

        // Position the menu in the centre of the screen.
        UCanvasPanelSlot* MenuSlot =
            Canvas->AddChildToCanvas(border);

        MenuSlot->SetAnchors(FAnchors(0.5f, 0.5f));
        MenuSlot->SetAlignment(FVector2D(0.5f, 0.5f));
        MenuSlot->SetPosition(FVector2D::ZeroVector);
        MenuSlot->SetSize(FVector2D(300.0f, 160.0f));

        // Create the New Game button.
        UButton* NewGameButton = WidgetTree->ConstructWidget<UButton>(
            UButton::StaticClass(),
            TEXT("New Game Button")
        );

        UTextBlock* NewGameText = WidgetTree->ConstructWidget<UTextBlock>(
            UTextBlock::StaticClass(),
            TEXT("New Game Button Text")
        );

        auto buttonTextColour = FSlateColor(FLinearColor::Black);
        NewGameText->SetColorAndOpacity(buttonTextColour);
		NewGameText->SetText(FText::FromString(TEXT("New Game")));

        NewGameButton->SetContent(NewGameText);

        NewGameButton->AddChild(NewGameText);

        NewGameButton->OnClicked.AddDynamic(
            this,
            &UMainMenuWidget::OnNewGameClicked
        );

        UVerticalBoxSlot* NewGameSlot =
            Menu->AddChildToVerticalBox(NewGameButton);

        NewGameSlot->SetPadding(FMargin(0, 5));
        NewGameSlot->SetSize(
            FSlateChildSize(ESlateSizeRule::Fill)
        );

        // Create the Exit button.
        UButton* ExitButton =
            WidgetTree->ConstructWidget<UButton>(
                UButton::StaticClass(),
                TEXT("ExitButton")
            );

        UTextBlock* ExitText =
            WidgetTree->ConstructWidget<UTextBlock>();

        ExitText->SetText(
            FText::FromString(TEXT("Exit"))
        );

        ExitText->SetColorAndOpacity(buttonTextColour);

        ExitButton->AddChild(ExitText);

        ExitButton->OnClicked.AddDynamic(
            this,
            &UMainMenuWidget::OnExitClicked
        );

        UVerticalBoxSlot* ExitSlot =
            Menu->AddChildToVerticalBox(ExitButton);

        ExitSlot->SetPadding(FMargin(0, 5));
        ExitSlot->SetSize(
            FSlateChildSize(ESlateSizeRule::Fill)
        );
    }

    return Super::RebuildWidget();
}

void UMainMenuWidget::OnNewGameClicked()
{
    UGameplayStatics::OpenLevel(
        this,
        FName(TEXT("/Game/Maps/CreateCharacter"))
    );
}

void UMainMenuWidget::OnExitClicked()
{
    UKismetSystemLibrary::QuitGame(
        this,
        GetOwningPlayer(),
        EQuitPreference::Quit,
        false
    );
}