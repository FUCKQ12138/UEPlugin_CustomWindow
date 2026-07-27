#include "WindowManager.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/SWindow.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSpacer.h"
#include "Framework/Application/SlateApplication.h"
#include "Framework/Docking/TabManager.h"
#include "SlateGlobals.h"

static const FString DefaultWindowName = TEXT("DefaultWindow");

struct FWindowEntry
{
    TSharedPtr<SWindow> SlateWindow;
    TSharedPtr<FTabManager> TabManager;
    TArray<UUserWidget*> Panels;
    TArray<FString> TabNames;
    FWindowInfo Info;
};

bool UWindowManager::CreateWindow(const FString& TabName, UUserWidget* Widget, const FWindowInfo& Info)
{
    if (!Widget)
        return false;

    if (auto* Entry = FindEntry(DefaultWindowName))
    {
        Widget->AddToRoot();
        Entry->Panels.Add(Widget);
        Entry->TabNames.Add(TabName);

        TSharedRef<SDockTab> NewTab = SNew(SDockTab)
            .TabRole(ETabRole::NomadTab)
            .Label(FText::FromString(TabName))
            .ContentPadding(FMargin(0))
            [
                SNew(SBox)
                [
                    Widget->TakeWidget()
                ]
            ];
        Entry->TabManager->InsertNewDocumentTab(FName(*TabName), FTabManager::ESearchPreference::RequireClosedTab, NewTab);
        return true;
    }

    auto Entry = MakeShared<FWindowEntry>();
    Entry->Info = Info;
    Entry->Panels.Add(Widget);
    Entry->TabNames.Add(TabName);
    Widget->AddToRoot();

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

    TSharedRef<SDockTab> OwnerTab = SNew(SDockTab)
        .TabRole(ETabRole::MajorTab)
        .ContentPadding(FMargin(0));

    Entry->TabManager = FGlobalTabmanager::Get()->NewTabManager(OwnerTab);

    TSharedRef<FTabManager::FLayout> Layout = FTabManager::NewLayout(FName("CustomWindowLayout"))
        ->AddArea
        (
            FTabManager::NewPrimaryArea()
            ->Split
            (
                FTabManager::NewStack()
                ->AddTab(FName(*TabName), ETabState::OpenedTab)
            )
        );

    OwnerTab->SetContent(Entry->TabManager->RestoreFrom(Layout, TSharedPtr<SWindow>()).ToSharedRef());

    Entry->SlateWindow->SetContent(OwnerTab);

    TSharedRef<SDockTab> FirstTab = SNew(SDockTab)
        .TabRole(ETabRole::NomadTab)
        .Label(FText::FromString(TabName))
        .ContentPadding(FMargin(0))
        [
            SNew(SBox)
            [
                Widget->TakeWidget()
            ]
        ];
    Entry->TabManager->InsertNewDocumentTab(FName(*TabName), FTabManager::ESearchPreference::RequireClosedTab, FirstTab);

    TWeakObjectPtr<UWindowManager> WeakThis(this);
    Entry->SlateWindow->GetOnWindowClosedEvent().AddLambda([WeakThis](const TSharedRef<SWindow>&)
    {
        if (!WeakThis.IsValid())
            return;
        WeakThis->RemoveEntry(DefaultWindowName);
    });

    FSlateApplication::Get().AddWindow(Entry->SlateWindow.ToSharedRef(), true);
    Entry->SlateWindow->SetWindowMode(EWindowMode::Windowed);
    Entry->SlateWindow->ShowWindow();

    FSlateThrottleManager::Get().DisableThrottle(true);

    Windows.Add(DefaultWindowName, Entry);
    return true;
}

int32 UWindowManager::AddPanelToWindow(const FString& /*WindowName*/, const FString& TabName, UUserWidget* Widget)
{
    if (!Widget)
        return -1;

    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry || !Entry->TabManager.IsValid())
        return -1;

    Widget->AddToRoot();
    int32 Index = Entry->Panels.Add(Widget);
    Entry->TabNames.Add(TabName);

    TSharedRef<SDockTab> NewTab = SNew(SDockTab)
        .TabRole(ETabRole::NomadTab)
        .Label(FText::FromString(TabName))
        .ContentPadding(FMargin(0))
        [
            SNew(SBox)
            [
                Widget->TakeWidget()
            ]
        ];
    Entry->TabManager->InsertNewDocumentTab(FName(*TabName), FTabManager::ESearchPreference::RequireClosedTab, NewTab);
    return Index;
}

bool UWindowManager::SwitchToPanel(const FString& /*WindowName*/, int32 PanelIndex)
{
    auto* Entry = FindEntry(DefaultWindowName);
    if (!Entry || !Entry->TabManager.IsValid() || !Entry->Panels.IsValidIndex(PanelIndex))
        return false;

    TSharedPtr<SDockTab> Tab = Entry->TabManager->FindExistingLiveTab(FName(*Entry->TabNames[PanelIndex]));
    if (Tab.IsValid())
    {
        Tab->ActivateInParent(ETabActivationCause::SetDirectly);
        return true;
    }
    return false;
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
        RemoveEntry(Name);
}

int32 UWindowManager::GetPanelCount(const FString& /*WindowName*/) const
{
    auto Ptr = Windows.Find(DefaultWindowName);
    return Ptr ? (*Ptr)->Panels.Num() : 0;
}

int32 UWindowManager::FindPanelIndexByTabName(const FString& TabName) const
{
    auto Ptr = Windows.Find(DefaultWindowName);
    if (!Ptr) return -1;
    for (int32 i = 0; i < (*Ptr)->TabNames.Num(); i++)
        if ((*Ptr)->TabNames[i] == TabName)
            return i;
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

    for (auto* Widget : Entry->Panels)
    {
        if (Widget)
        {
            Widget->RemoveFromRoot();
            Widget->MarkAsGarbage();
        }
    }
    Entry->Panels.Empty();
    Entry->TabNames.Empty();

    if (Entry->SlateWindow.IsValid())
    {
        Entry->SlateWindow->SetContent(SNew(SSpacer));
        FSlateApplication::Get().DestroyWindowImmediately(Entry->SlateWindow.ToSharedRef());
    }
    Entry->TabManager.Reset();
}
