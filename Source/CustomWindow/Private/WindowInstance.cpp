#include "WindowInstance.h"
#include "WindowManager.h"
#include "CustomWindow.h"
#include "Blueprint/UserWidget.h"
#include "Engine/Engine.h"

void UWindowInstance::Shutdown()
{
    Super::Shutdown();
}

void UWindowInstance::OnStart()
{
}

void UWindowInstance::TestTabWindow()
{
    auto* Mgr = FCustomWindowModule::GetWindowManager();
    if (!Mgr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("WindowManager not available"));
        return;
    }

    UUserWidget* Widget1 = NewObject<UUserWidget>(this);
    UUserWidget* Widget2 = NewObject<UUserWidget>(this);

    Mgr->CreateWindow(TEXT("红色面板"), Widget1,
        FWindowInfo(FVector2D(800, 600), true, false, TEXT("红色面板"), EWindowSizeRule::UserSized, 5.0f));
    Mgr->CreateWindow(TEXT("蓝色面板"), Widget2,
        FWindowInfo(FVector2D(800, 600), true, false, TEXT("蓝色面板"), EWindowSizeRule::UserSized, 5.0f));

    int32 Count = Mgr->GetPanelCount(TEXT(""));
    if (Count == 2)
    {
        GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green,
            FString::Printf(TEXT("Test OK: 面板数=%d, 两个tab在同一个默认窗口中!"), Count));
        UE_LOG(LogTemp, Log, TEXT("TestTabWindow SUCCESS: PanelCount=%d"), Count);
    }
    else
    {
        GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red,
            FString::Printf(TEXT("Test FAIL: 面板数=%d (应为2)"), Count));
        UE_LOG(LogTemp, Error, TEXT("TestTabWindow FAILED: PanelCount=%d (expected 2)"), Count);
    }
}

void UWindowInstance::DestroyAllWindows()
{
    auto* Mgr = FCustomWindowModule::GetWindowManager();
    if (Mgr)
        Mgr->DestroyAllWindows();
}
