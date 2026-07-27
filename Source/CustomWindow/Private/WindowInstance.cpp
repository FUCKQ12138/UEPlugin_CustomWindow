#include "WindowInstance.h"
#include "WindowManager.h"

void UWindowInstance::Shutdown()
{
    Super::Shutdown();
    if (WindowManagerInstance)
    {
        WindowManagerInstance->DestroyAllWindows();
        WindowManagerInstance->RemoveFromRoot();
        WindowManagerInstance = nullptr;
    }
}

void UWindowInstance::OnStart()
{
    WindowManagerInstance = NewObject<UWindowManager>();
    WindowManagerInstance->AddToRoot();
}

void UWindowInstance::DestroyAllWindows()
{
    if (WindowManagerInstance)
    {
        WindowManagerInstance->DestroyAllWindows();
    }
}
