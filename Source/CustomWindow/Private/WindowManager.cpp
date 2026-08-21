#include "WindowManager.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/SOverlay.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SWindow.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSpacer.h"
#include "Framework/Application/SlateApplication.h"
#include "Styling/CoreStyle.h"
#include "SlateGlobals.h"

void UWindowManager::RebuildContent()
{
	if (!MainWindow.IsValid())
		return;

	ActiveIndex = FMath::Clamp(ActiveIndex, 0, FMath::Max(0, TabTitles.Num() - 1));

	if (TabSizes.IsValidIndex(ActiveIndex))
		MainWindow->Resize(TabSizes[ActiveIndex]);

	TSharedRef<SHorizontalBox> TabBox = SNew(SHorizontalBox);
	TWeakObjectPtr<UWindowManager> WeakThis(this);
	for (int32 i = 0; i < TabTitles.Num(); i++)
	{
		int32 TabIdx = i;
		TabBox->AddSlot()
			.AutoWidth()
			.Padding(FMargin(0))
			[
				SNew(SButton)
					.ContentPadding(FMargin(20, 8, 20, 8))
					.OnClicked_Lambda([WeakThis, TabIdx]()
					{
						if (!WeakThis.IsValid()) return FReply::Handled();
						WeakThis->ActiveIndex = TabIdx;
						WeakThis->RebuildContent();
						return FReply::Handled();
					})
					[
						SNew(STextBlock)
							.Text(FText::FromString(TabTitles[i]))
							.Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
					]
			];
	}

	TSharedRef<SOverlay> Overlay = SNew(SOverlay);
	ContentOverlay = Overlay;
	for (int32 i = 0; i < UMG_Instances.Num(); i++)
	{
		if (!UMG_Instances[i]) continue;
		Overlay->AddSlot()
			.HAlign(HAlign_Fill)
			.VAlign(VAlign_Fill)
			[
				SNew(SBox)
					.Visibility(i == ActiveIndex ? EVisibility::SelfHitTestInvisible : EVisibility::Hidden)
					[
						UMG_Instances[i]->TakeWidget()
					]
			];
	}

	MainWindow->SetContent(
		SNew(SVerticalBox)
		+ SVerticalBox::Slot()
			.AutoHeight()
			[
				SNew(SBorder)
					.BorderImage(FCoreStyle::Get().GetBrush("ToolPanel.GroupBorder"))
					.Padding(FMargin(0))
					[
						TabBox
					]
			]
		+ SVerticalBox::Slot()
			.FillHeight(1.0f)
			[
				Overlay
			]
	);
}

bool UWindowManager::AddNewWindow(UUserWidget* const InUserWideget, const FString PanelName, FVector2D PanelSize, bool IsTopWindow, bool bIsIndependent)
{
	if (!InUserWideget)
		return false;
	if (bIsCreatingWindow)
		return false;

	// Independent window: not part of the tab container, managed by its own SWindow
	if (bIsIndependent)
	{
		if (TSharedPtr<SWindow>* Existing = IndependentWindows.Find(PanelName))
		{
			// Refresh the content of the existing independent window
			if (Existing->IsValid())
			{
				IndependentWidgets.FindOrAdd(PanelName) = InUserWideget;
				InUserWideget->TakeWidget();
				(*Existing)->SetContent(InUserWideget->TakeWidget());
				(*Existing)->ShowWindow();
			}
			else
			{
				IndependentWindows.Remove(PanelName);
				IndependentWidgets.Remove(PanelName);
			}
			return true;
		}

		bIsCreatingWindow = true;

		TSharedRef<SWindow> Win = SNew(SWindow)
			.ScreenPosition(FVector2D(0, 0))
			.AutoCenter(EAutoCenter::PrimaryWorkArea)
			.ClientSize(PanelSize)
			.SizingRule(ESizingRule::UserSized)
			.Title(FText::GetEmpty())
			.CreateTitleBar(true)
			.UseOSWindowBorder(false)
			.UserResizeBorder(true)
			.LayoutBorder(0.f)
			.HasCloseButton(true)
			.SupportsMaximize(true)
			.IsTopmostWindow(IsTopWindow);

		Win->SetContent(InUserWideget->TakeWidget());

		IndependentWindows.Add(PanelName, Win);
		IndependentWidgets.Add(PanelName, InUserWideget);
		AllWindows.Add(Win);

		TWeakObjectPtr<UWindowManager> WeakWin(this);
		Win->GetOnWindowClosedEvent().AddLambda([WeakWin, PanelName](const TSharedRef<SWindow>&)
		{
			if (!WeakWin.IsValid()) return;
			WeakWin->IndependentWindows.Remove(PanelName);
			WeakWin->IndependentWidgets.Remove(PanelName);
			WeakWin->AllWindows.RemoveAll([](const TSharedPtr<SWindow>& W) { return !W.IsValid(); });
		});

		FSlateApplication::Get().AddWindow(Win, true);
		Win->SetWindowMode(EWindowMode::Windowed);
		Win->ShowWindow();
		FSlateThrottleManager::Get().DisableThrottle(true);

		bIsCreatingWindow = false;
		return true;
	}

	if (!MainWindow.IsValid())
	{
		bIsCreatingWindow = true;

		UMG_Instances.Add(InUserWideget);
		UMG_INS_MAP.Add(PanelName, InUserWideget);
		TabTitles.Add(PanelName);
		TabSizes.Add(PanelSize);
		ActiveIndex = 0;

		InUserWideget->TakeWidget();

		MainWindow = SNew(SWindow)
			.ScreenPosition(FVector2D(0, 0))
			.AutoCenter(EAutoCenter::PrimaryWorkArea)
			.ClientSize(PanelSize)
			.SizingRule(ESizingRule::UserSized)
			.Title(FText::GetEmpty())
			.CreateTitleBar(true)
			.UseOSWindowBorder(false)
			.UserResizeBorder(true)
			.LayoutBorder(0.f)
			.HasCloseButton(true)
			.SupportsMaximize(true)
			.IsTopmostWindow(IsTopWindow);

		AllWindows.Add(MainWindow);

		TWeakObjectPtr<UWindowManager> WeakWin(this);
		MainWindow->GetOnWindowClosedEvent().AddLambda([WeakWin](const TSharedRef<SWindow>&)
		{
			if (!WeakWin.IsValid()) return;
			WeakWin->MainWindow.Reset();
			WeakWin->ContentOverlay.Reset();
			WeakWin->AllWindows.RemoveAll([](const TSharedPtr<SWindow>& W) { return !W.IsValid(); });
			WeakWin->UMG_Instances.Empty();
			WeakWin->UMG_INS_MAP.Empty();
			WeakWin->TabTitles.Empty();
			WeakWin->TabSizes.Empty();
			WeakWin->ActiveIndex = 0;
		});

		RebuildContent();

		FSlateApplication::Get().AddWindow(MainWindow.ToSharedRef(), true);
		MainWindow->SetWindowMode(EWindowMode::Windowed);
		MainWindow->ShowWindow();
		FSlateThrottleManager::Get().DisableThrottle(true);

		bIsCreatingWindow = false;
		return true;
	}

	if (UMG_INS_MAP.Contains(PanelName))
	{
		int32 Idx = TabTitles.IndexOfByKey(PanelName);
		if (Idx >= 0 && UMG_Instances.IsValidIndex(Idx))
		{
			UMG_Instances[Idx] = InUserWideget;
			UMG_INS_MAP[PanelName] = InUserWideget;
			TabSizes[Idx] = PanelSize;
			InUserWideget->TakeWidget();
			ActiveIndex = Idx;
			RebuildContent();
		}
		return true;
	}

	UMG_Instances.Add(InUserWideget);
	UMG_INS_MAP.Add(PanelName, InUserWideget);
	TabTitles.Add(PanelName);
	TabSizes.Add(PanelSize);
	ActiveIndex = TabTitles.Num() - 1;
	InUserWideget->TakeWidget();
	RebuildContent();
	return true;
}

void UWindowManager::LoadWindow(const FString PanelName, FVector2D WindowSize)
{
	// Show or recreate an independent window
	if (IndependentWindows.Contains(PanelName) || IndependentWidgets.Contains(PanelName))
	{
		if (UUserWidget** Widget = IndependentWidgets.Find(PanelName))
		{
			AddNewWindow(*Widget, PanelName, WindowSize, true, true);
		}
		return;
	}
	if (MainWindow.IsValid())
	{
		int32 Idx = TabTitles.IndexOfByKey(PanelName);
		if (Idx >= 0)
		{
			ActiveIndex = Idx;
			RebuildContent();
		}
		return;
	}
	if (UUserWidget** Widget = UMG_INS_MAP.Find(PanelName))
	{
		AddNewWindow(*Widget, PanelName, WindowSize);
	}
}

void UWindowManager::DestroyWindow(const TSharedRef<SWindow> TRefWindow)
{
}

bool UWindowManager::DestroyWindow(const FString PanelName)
{
	// Destroy an independent window if it exists
	if (TSharedPtr<SWindow>* Win = IndependentWindows.Find(PanelName))
	{
		if (Win->IsValid())
		{
			Win->Get()->GetOnWindowClosedEvent().Clear();
			Win->Get()->SetContent(SNew(SSpacer));
			FSlateApplication::Get().DestroyWindowImmediately(Win->ToSharedRef());
		}
		IndependentWindows.Remove(PanelName);
		IndependentWidgets.Remove(PanelName);
		return true;
	}

	int32 Idx = TabTitles.IndexOfByKey(PanelName);
	if (Idx < 0)
		return false;

	UMG_Instances.RemoveAt(Idx);
	UMG_INS_MAP.Remove(PanelName);
	TabTitles.RemoveAt(Idx);
	TabSizes.RemoveAt(Idx);

	if (TabTitles.Num() == 0)
	{
		DestroyAllWindow();
		return true;
	}

	if (ActiveIndex >= TabTitles.Num())
		ActiveIndex = TabTitles.Num() - 1;
	RebuildContent();
	return true;
}

void UWindowManager::DestroyAllWindow()
{
	if (bIsDestroying)
		return;
	bIsDestroying = true;

	for (auto& Win : AllWindows)
	{
		if (Win.IsValid())
		{
			Win->GetOnWindowClosedEvent().Clear();
			Win->SetContent(SNew(SSpacer));
			FSlateApplication::Get().DestroyWindowImmediately(Win.ToSharedRef());
		}
	}
	AllWindows.Empty();
	MainWindow.Reset();
	ContentOverlay.Reset();
	UMG_Instances.Empty();
	UMG_INS_MAP.Empty();
	TabTitles.Empty();
	TabSizes.Empty();
	IndependentWindows.Empty();
	IndependentWidgets.Empty();
	ActiveIndex = 0;
	bIsDestroying = false;
}
