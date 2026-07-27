#include "WindowManager.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SWindow.h"
#include "Framework/Application/SlateApplication.h"
#include "SlateGlobals.h"
#include "Styling/CoreStyle.h"

static const FString DefaultWindowName = TEXT("DefaultWindow");

struct FWindowEntry
{
    TSharedPtr<SWindow> SlateWindow;
    TSharedPtr<SBox> ContentBox;
    TArray<UUserWidget*> Panels;
    TArray<FString> TabNames;
    int32 ActivePanelIndex = 0;
    FWindowInfo Info;
};

void UWindowManager::RebuildMainLayout(FWindowEntry* Entry)
{
    auto NewTabBar = SNew(SHorizontalBox);
    TWeakObjectPtr<UWindowManager> WeakThis(this);

    for (int32 i = 0; i < Entry->TabNames.Num(); i++)
    {
        int32 TabIdx = i;
        bool bIsActive = (i == Entry->ActivePanelIndex);

        NewTabBar->AddSlot()
            .AutoWidth()
            .Padding(FMargin(1, 0, 1, 0))
            [
                SNew(SButton)
                    .ContentPadding(FMargin(12, 3, 12, 3))
                    .ButtonColorAndOpacity(bIsActive ? FLinearColor(0.25f, 0.25f, 0.25f) : FLinearColor(0.12f, 0.12f, 0.12f))
                    .OnClicked_Lambda([WeakThis, TabIdx]()
                    {
                        if (WeakThis.IsValid())
                            WeakThis->SwitchToPanel(DefaultWindowName, TabIdx);
                        return FReply::Handled();
                    })
                    [
                        SNew(STextBlock)
                            .Text(FText::FromString(Entry->TabNames[i]))
                            .ColorAndOpacity(bIsActive ? FLinearColor::White : FLinearColor(0.6f, 0.6f, 0.6f))
                    ]
            ];
    }

    auto NewLayout = SNew(SVerticalBox)
        + SVerticalBox::Slot()
            .AutoHeight()
            [
                SNew(SBorder)
                    .BorderImage(FCoreStyle::Get().GetBrush("NoBorder"))
                    .Padding(FMargin(4, 2, 4, 0))
                    [
                        NewTabBar
                    ]
            ]
        + SVerticalBox::Slot()
            .FillHeight(1.0f)
            [
                Entry->ContentBox.ToSharedRef()
            ];

    Entry->SlateWindow->SetContent(NewLayout);
}

bool UWindowManager::CreateWindow(const FString& TabName, UUserWidget* Widget, const FWindowInfo& Info)
{
    if (!Widget)
        return false;

    if (auto* Entry = FindEntry(DefaultWindowName))
    {
        int32 Index = Entry->Panels.Add(Widget);
        Entry->TabNames.Add(TabName);
        Widget->AddToRoot();
        Entry->ActivePanelIndex = Index;
        Entry->ContentBox->SetContent(Widget->TakeWidget());
        RebuildMainLayout(Entry);
        return true;
    }

    auto Entry = MakeShared<FWindowEntry>();
    Entry->Info = Info;
    Entry->Panels.Add(Widget);
    Entry->TabNames.Add(TabName);

    Entry->ContentBox = SNew(SBox)
        [ Widget->TakeWidget() ];

    Entry->SlateWindow = SNew(SWindow)
        .ScreenPosition(FVector2D(0, 0))
        .AutoCenter(EAutoCenter::PrimaryWorkArea)
        .ClientSize(Info.Size)
        .SizingRule((ESizingRule)Info.WindowSizingRule)
        .Title(FText::FromString(Info.TitleName))
        .CreateTitleBar(true)
        .UseOSWindowBorder(false)
        .UserResizeBorder(true)
        .LayoutBorder(Info.WindowBorderMargin)
        .HasCloseButton(Info.HasClose)
        .SupportsMaximize(true)
        .IsTopmostWindow(Info.IsTop);

    TWeakObjectPtr<UWindowManager> WeakThis(this);
    Entry->SlateWindow->GetOnWindowClosedEvent().AddLambda([WeakThis](const TSharedRef<SWindow>&)
    {
        if (!WeakThis.IsValid())
            return;
        auto Ptr = WeakThis->Windows.Find(DefaultWindowName);
        if (Ptr)
        {
            for (auto* W : (*Ptr)->Panels)
            {
                if (W) W->RemoveFromRoot();
            }
            WeakThis->Windows.Remove(DefaultWindowName);
        }
    });

    RebuildMainLayout(&Entry.Get());

    FSlateApplication::Get().AddWindow(Entry->SlateWindow.ToSharedRef(), true);
    Entry->SlateWindow->SetWindowMode(EWindowMode::Windowed);
    Entry->SlateWindow->ShowWindow();

    Widget->AddToRoot();
    FSlateThrottleManager::Get().DisableThrottle(true);

    Windows.Add(DefaultWindowName, Entry);
    return true;
}

int32 UWindowManager::AddPanelToWindow(const FString& /*WindowName*/, const FString& TabName, UUserWidget* Widget)
{
    if (!Widget)
        return -1;

    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry)
        return -1;

    int32 Index = Entry->Panels.Add(Widget);
    Entry->TabNames.Add(TabName);
    Widget->AddToRoot();
    Entry->ActivePanelIndex = Index;
    Entry->ContentBox->SetContent(Widget->TakeWidget());
    RebuildMainLayout(Entry);
    return Index;
}

bool UWindowManager::SwitchToPanel(const FString& /*WindowName*/, int32 PanelIndex)
{
    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry || !Entry->Panels.IsValidIndex(PanelIndex))
        return false;

    if (Entry->ActivePanelIndex == PanelIndex)
        return true;

    Entry->ActivePanelIndex = PanelIndex;
    Entry->ContentBox->SetContent(Entry->Panels[PanelIndex]->TakeWidget());
    RebuildMainLayout(Entry);
    return true;
}

bool UWindowManager::RemovePanelFromWindow(const FString& /*WindowName*/, int32 PanelIndex)
{
    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry || !Entry->Panels.IsValidIndex(PanelIndex))
        return false;

    UUserWidget* Widget = Entry->Panels[PanelIndex];
    Widget->RemoveFromRoot();
    Entry->Panels.RemoveAt(PanelIndex);
    Entry->TabNames.RemoveAt(PanelIndex);

    if (Entry->Panels.Num() == 0)
    {
        RemoveEntry(DefaultWindowName);
        return true;
    }

    if (PanelIndex <= Entry->ActivePanelIndex && Entry->ActivePanelIndex > 0)
    {
        Entry->ActivePanelIndex--;
    }
    if (Entry->ActivePanelIndex >= Entry->Panels.Num())
    {
        Entry->ActivePanelIndex = Entry->Panels.Num() - 1;
    }

    Entry->ContentBox->SetContent(Entry->Panels[Entry->ActivePanelIndex]->TakeWidget());
    RebuildMainLayout(Entry);
    return true;
}

bool UWindowManager::DestroyWindow(const FString& /*WindowName*/)
{
    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry)
        return false;

    RemoveEntry(DefaultWindowName);
    return true;
}

void UWindowManager::DestroyAllWindows()
{
    TArray<FString> Names;
    Windows.GetKeys(Names);
    for (const FString& Name : Names)
    {
        RemoveEntry(Name);
    }
}

int32 UWindowManager::GetPanelCount(const FString& /*WindowName*/) const
{
    auto Ptr = Windows.Find(DefaultWindowName);
    return Ptr ? (*Ptr)->Panels.Num() : 0;
}

int32 UWindowManager::FindPanelIndexByTabName(const FString& TabName) const
{
    auto Ptr = Windows.Find(DefaultWindowName);
    if (!Ptr)
        return -1;
    for (int32 i = 0; i < (*Ptr)->TabNames.Num(); i++)
    {
        if ((*Ptr)->TabNames[i] == TabName)
            return i;
    }
    return -1;
}

FWindowEntry* UWindowManager::FindEntry(const FString& WindowName)
{
    auto Ptr = Windows.Find(WindowName);
    return Ptr ? Ptr->Get() : nullptr;
}

void UWindowManager::RemoveEntry(const FString& WindowName)
{
    auto Ptr = Windows.Find(WindowName);
    if (!Ptr)
        return;

    auto Entry = *Ptr;
    Windows.Remove(WindowName);

    if (Entry->SlateWindow.IsValid())
    {
        Entry->SlateWindow->RequestDestroyWindow();
    }

    for (auto* Widget : Entry->Panels)
    {
        if (Widget)
            Widget->RemoveFromRoot();
    }
}
