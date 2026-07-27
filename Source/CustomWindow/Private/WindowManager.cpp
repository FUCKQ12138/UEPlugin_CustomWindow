#include "WindowManager.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SWindow.h"
#include "Widgets/Layout/SSpacer.h"
#include "Framework/Application/SlateApplication.h"
#include "SlateGlobals.h"
#include "Styling/CoreStyle.h"

static const FString DefaultWindowName = TEXT("DefaultWindow");

struct FWindowEntry
{
    TSharedPtr<SWindow> SlateWindow;
    TSharedPtr<SBox> ContentBox;
    int32 ActivePanelIndex = 0;
    FWindowInfo Info;
};

void UWindowManager::RebuildMainLayout(FWindowEntry* Entry)
{
    auto NewTabBar = SNew(SHorizontalBox);
    TWeakObjectPtr<UWindowManager> WeakThis(this);

    for (int32 i = 0; i < WidgetRefs.Num(); i++)
    {
        int32 TabIdx = i;
        bool bIsActive = (i == Entry->ActivePanelIndex);

        NewTabBar->AddSlot()
            .AutoWidth()
            .Padding(FMargin(2, 0, 2, 0))
            [
                SNew(SButton)
                    .ContentPadding(FMargin(14, 4, 14, 4))
                    .ButtonColorAndOpacity(bIsActive ? FLinearColor(0.32f, 0.32f, 0.32f) : FLinearColor(0.09f, 0.09f, 0.09f))
                    .OnClicked_Lambda([WeakThis, TabIdx]()
                    {
                        if (WeakThis.IsValid())
                            WeakThis->SwitchToPanel(DefaultWindowName, TabIdx);
                        return FReply::Handled();
                    })
                    [
                        SNew(STextBlock)
                            .Text(FText::FromString(TabTitles[i]))
                            .ColorAndOpacity(bIsActive ? FLinearColor::White : FLinearColor(0.85f, 0.85f, 0.85f))
                            .Font(FCoreStyle::GetDefaultFontStyle("Regular", 11))
                    ]
            ];
    }

    Entry->SlateWindow->SetContent(
        SNew(SVerticalBox)
        + SVerticalBox::Slot()
            .AutoHeight()
            [
                SNew(SBorder)
                    .BorderImage(FCoreStyle::Get().GetBrush("ToolPanel.GroupBorder"))
                    .Padding(FMargin(0))
                    .BorderBackgroundColor(FLinearColor(0.04f, 0.04f, 0.04f))
                    [
                        NewTabBar
                    ]
            ]
        + SVerticalBox::Slot()
            .FillHeight(1.0f)
            [
                SNew(SBorder)
                    .BorderImage(FCoreStyle::Get().GetBrush("ToolPanel.GroupBorder"))
                    .BorderBackgroundColor(FLinearColor(0.06f, 0.06f, 0.06f))
                    .Padding(FMargin(0))
                    [
                        Entry->ContentBox.ToSharedRef()
                    ]
            ]
    );
}

bool UWindowManager::CreateWindow(const FString& TabName, UUserWidget* Widget, const FWindowInfo& Info)
{
    if (!Widget)
        return false;

    if (auto* Entry = FindEntry(DefaultWindowName))
    {
        WidgetRefs.Add(Widget);
        TabTitles.Add(TabName);
        Entry->ActivePanelIndex = WidgetRefs.Num() - 1;
        Entry->ContentBox->SetContent(Widget->TakeWidget());
        RebuildMainLayout(Entry);
        return true;
    }

    auto Entry = MakeShared<FWindowEntry>();
    Entry->Info = Info;
    Entry->ContentBox = SNew(SBox) [ Widget->TakeWidget() ];
    WidgetRefs.Add(Widget);
    TabTitles.Add(TabName);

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
        .HasCloseButton(true)
        .SupportsMaximize(true)
        .SupportsMinimize(true)
        .IsTopmostWindow(Info.IsTop);

    TWeakObjectPtr<UWindowManager> WeakThis(this);
    Entry->SlateWindow->GetOnWindowClosedEvent().AddLambda([WeakThis](const TSharedRef<SWindow>&)
    {
        if (!WeakThis.IsValid()) return;
        auto Ptr = WeakThis->Windows.Find(DefaultWindowName);
        if (Ptr)
        {
            (*Ptr)->SlateWindow.Reset();
            WeakThis->Windows.Remove(DefaultWindowName);
        }
    });

    RebuildMainLayout(&Entry.Get());

    FSlateApplication::Get().AddWindow(Entry->SlateWindow.ToSharedRef(), true);
    Entry->SlateWindow->SetWindowMode(EWindowMode::Windowed);
    Entry->SlateWindow->ShowWindow();
    FSlateThrottleManager::Get().DisableThrottle(true);

    Windows.Add(DefaultWindowName, Entry);
    return true;
}

int32 UWindowManager::AddPanelToWindow(const FString& /*WindowName*/, const FString& TabName, UUserWidget* Widget)
{
    if (!Widget) return -1;
    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry) return -1;

    WidgetRefs.Add(Widget);
    TabTitles.Add(TabName);
    Entry->ActivePanelIndex = WidgetRefs.Num() - 1;
    Entry->ContentBox->SetContent(Widget->TakeWidget());
    RebuildMainLayout(Entry);
    return WidgetRefs.Num() - 1;
}

bool UWindowManager::SwitchToPanel(const FString& /*WindowName*/, int32 PanelIndex)
{
    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry || !WidgetRefs.IsValidIndex(PanelIndex) || !WidgetRefs[PanelIndex])
        return false;
    if (Entry->ActivePanelIndex == PanelIndex) return true;
    Entry->ActivePanelIndex = PanelIndex;
    Entry->ContentBox->SetContent(WidgetRefs[PanelIndex]->TakeWidget());
    RebuildMainLayout(Entry);
    return true;
}

bool UWindowManager::RemovePanelFromWindow(const FString& /*WindowName*/, int32 PanelIndex)
{
    if (!WidgetRefs.IsValidIndex(PanelIndex)) return false;
    WidgetRefs.RemoveAt(PanelIndex);
    TabTitles.RemoveAt(PanelIndex);

    if (WidgetRefs.Num() == 0)
    {
        DestroyWindow(DefaultWindowName);
        return true;
    }

    auto* Entry = FindEntry(DefaultWindowName);
    if (Entry)
    {
        if (PanelIndex <= Entry->ActivePanelIndex && Entry->ActivePanelIndex > 0)
            Entry->ActivePanelIndex--;
        if (Entry->ActivePanelIndex >= WidgetRefs.Num())
            Entry->ActivePanelIndex = WidgetRefs.Num() - 1;
        if (WidgetRefs[Entry->ActivePanelIndex])
            Entry->ContentBox->SetContent(WidgetRefs[Entry->ActivePanelIndex]->TakeWidget());
        RebuildMainLayout(Entry);
    }
    return true;
}

bool UWindowManager::DestroyWindow(const FString& /*WindowName*/)
{
    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry) return false;
    RemoveEntry(DefaultWindowName);
    return true;
}

void UWindowManager::DestroyAllWindows()
{
    TArray<FString> Names;
    Windows.GetKeys(Names);
    for (const FString& Name : Names)
        RemoveEntry(Name);
    WidgetRefs.Empty();
    TabTitles.Empty();
}

int32 UWindowManager::GetPanelCount(const FString& /*WindowName*/) const
{
    return WidgetRefs.Num();
}

int32 UWindowManager::FindPanelIndexByTabName(const FString& TabName) const
{
    for (int32 i = 0; i < TabTitles.Num(); i++)
        if (TabTitles[i] == TabName) return i;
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
    if (!Ptr) return;

    auto Entry = *Ptr;
    Windows.Remove(WindowName);

    if (Entry->SlateWindow.IsValid())
    {
        Entry->SlateWindow->SetContent(SNew(SSpacer));
        FSlateApplication::Get().DestroyWindowImmediately(Entry->SlateWindow.ToSharedRef());
    }

    WidgetRefs.Empty();
    TabTitles.Empty();
}
