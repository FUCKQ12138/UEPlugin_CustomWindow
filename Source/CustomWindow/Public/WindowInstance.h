#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WindowInstance.generated.h"

class UWindowManager;

UCLASS()
class CUSTOMWINDOW_API UWindowInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    virtual void Shutdown() override;
    virtual void OnStart() override;

    void DestroyAllWindows();

    UFUNCTION(Exec)
    void TestTabWindow();

    UWindowManager& GetWindowManager()
    {
        return *WindowManagerInstance;
    }

protected:
    UPROPERTY()
    UWindowManager* WindowManagerInstance = nullptr;
};
