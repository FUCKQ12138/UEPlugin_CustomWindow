#include "WindowInstance.h"
#include "WindowManager.h"
#include "Blueprint/UserWidget.h"

void UWindowInstance::Shutdown()
{
    if (WindowManagerInstance)
    {
        WindowManagerInstance->DestroyAllWindows();
        WindowManagerInstance->RemoveFromRoot();
        WindowManagerInstance = nullptr;
    }
    Super::Shutdown();
}

void UWindowInstance::OnStart()
{
    WindowManagerInstance = NewObject<UWindowManager>();
    WindowManagerInstance->AddToRoot();
}

void UWindowInstance::TestTabWindow()
{
    if (!WindowManagerInstance)
    {
        GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("WindowManager not available"));
        return;
    }

    UUserWidget* Widget1 = NewObject<UUserWidget>(this);
    Widget1->AddToRoot();
    UUserWidget* Widget2 = NewObject<UUserWidget>(this);
    Widget2->AddToRoot();

    WindowManagerInstance->CreateWindow(TEXT("红色面板"), Widget1,
        FWindowInfo(FVector2D(800, 600), true, false, TEXT("红色面板"), EWindowSizeRule::UserSized, 5.0f));
    WindowManagerInstance->CreateWindow(TEXT("蓝色面板"), Widget2,
        FWindowInfo(FVector2D(800, 600), true, false, TEXT("蓝色面板"), EWindowSizeRule::UserSized, 5.0f));

    int32 Count = WindowManagerInstance->GetPanelCount(TEXT(""));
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
    if (WindowManagerInstance)
    {
        WindowManagerInstance->DestroyAllWindows();
    }
}
