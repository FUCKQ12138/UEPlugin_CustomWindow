#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WindowInstance.generated.h"

UCLASS()
class CUSTOMWINDOW_API UWindowInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    virtual void Shutdown() override;
    virtual void OnStart() override;

    UFUNCTION(Exec)
    void TestTabWindow();

    void DestroyAllWindows();
};
