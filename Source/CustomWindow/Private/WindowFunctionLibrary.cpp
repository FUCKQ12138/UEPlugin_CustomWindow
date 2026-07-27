#include "WindowFunctionLibrary.h"
#include "WindowInstance.h"
#include "CustomWindow.h"
#include "Blueprint/UserWidget.h"
#include "Engine/Engine.h"

static UWindowManager* GetManager(UObject* WorldContextObject)
{
    UGameInstance* Instance = GEngine->GetWorldFromContextObjectChecked(WorldContextObject)->GetGameInstance();
    auto* WndInst = Cast<UWindowInstance>(Instance);
    if (WndInst)
        return &WndInst->GetWindowManager();
    return FCustomWindowModule::GetWindowManager();
}

bool UWindowFunctionLibrary::CreateNewWindow(UObject* WorldContextObject, FText PanelName, UUserWidget* InWidget, FVector2D Size, bool HasClose, bool IsTop, float BorderSize, EWindowSizeRule SizeRule)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return false;
    }
    FString Name = PanelName.ToString();
    return Mgr->CreateWindow(Name, InWidget, FWindowInfo(Size, HasClose, IsTop, Name, SizeRule, BorderSize));
}

bool UWindowFunctionLibrary::DestroyWindow(UObject* WorldContextObject, FText PanelName)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return false;
    }
    return Mgr->DestroyWindow(PanelName.ToString());
}

void UWindowFunctionLibrary::LoadWindow(UObject* WorldContextObject, FText PanelName)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return;
    }
    FString Name = PanelName.ToString();
    int32 Index = Mgr->FindPanelIndexByTabName(Name);
    if (Index >= 0)
        Mgr->SwitchToPanel(Name, Index);
}

void UWindowFunctionLibrary::DestroyAllWindow(UObject* WorldContextObject)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return;
    }
    Mgr->DestroyAllWindows();
}

int32 UWindowFunctionLibrary::AddPanelToWindow(UObject* WorldContextObject, FText PanelName, FText TabName, UUserWidget* InWidget)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return -1;
    }
    return Mgr->AddPanelToWindow(PanelName.ToString(), TabName.ToString(), InWidget);
}

bool UWindowFunctionLibrary::SwitchToPanel(UObject* WorldContextObject, FText PanelName, int32 PanelIndex)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return false;
    }
    return Mgr->SwitchToPanel(PanelName.ToString(), PanelIndex);
}

bool UWindowFunctionLibrary::RemovePanelFromWindow(UObject* WorldContextObject, FText PanelName, int32 PanelIndex)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return false;
    }
    return Mgr->RemovePanelFromWindow(PanelName.ToString(), PanelIndex);
}

int32 UWindowFunctionLibrary::GetPanelCount(UObject* WorldContextObject, FText PanelName)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return 0;
    }
    return Mgr->GetPanelCount(PanelName.ToString());
}

void UWindowFunctionLibrary::TestTabWindow(UObject* WorldContextObject)
{
    auto* Mgr = GetManager(WorldContextObject);
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("GameInstance must be WindowInstance to use CustomWindow"));
        return;
    }

    UUserWidget* Widget1 = NewObject<UUserWidget>();
    Widget1->AddToRoot();
    UUserWidget* Widget2 = NewObject<UUserWidget>();
    Widget2->AddToRoot();

    Mgr->CreateWindow(TEXT("红色面板"), Widget1, FWindowInfo(FVector2D(800, 600), true, false, TEXT("红色面板"), EWindowSizeRule::UserSized, 5.0f));
    Mgr->CreateWindow(TEXT("蓝色面板"), Widget2, FWindowInfo(FVector2D(800, 600), true, false, TEXT("蓝色面板"), EWindowSizeRule::UserSized, 5.0f));

    int32 Count = Mgr->GetPanelCount(TEXT(""));
    UE_LOG(LogTemp, Log, TEXT("TestTabWindow: 面板数=%d"), Count);

    if (Count == 2)
        GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green,
            FString::Printf(TEXT("成功: 两个tab在同一个默认窗口中! 面板数=%d"), Count));
    else
        GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red,
            FString::Printf(TEXT("失败: 面板数=%d (应为2)"), Count));
}
