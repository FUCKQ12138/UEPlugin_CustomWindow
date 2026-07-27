#include "WindowFunctionLibrary.h"
#include "WindowInstance.h"
#include "Engine/Engine.h"

static UWindowManager* GetManager(UObject* WorldContextObject)
{
    UGameInstance* Instance = GEngine->GetWorldFromContextObjectChecked(WorldContextObject)->GetGameInstance();
    auto* WndInst = Cast<UWindowInstance>(Instance);
    return WndInst ? &WndInst->GetWindowManager() : nullptr;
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
