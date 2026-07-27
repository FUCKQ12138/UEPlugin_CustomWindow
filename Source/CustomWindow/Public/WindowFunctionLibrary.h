#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "WindowManager.h"
#include "WindowFunctionLibrary.generated.h"

UCLASS()
class CUSTOMWINDOW_API UWindowFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static bool CreateNewWindow(UObject* WorldContextObject,
        FText PanelName,
        UUserWidget* InWidget,
        FVector2D Size = FVector2D(1280, 720),
        bool HasClose = true,
        bool IsTop = false,
        float BorderSize = 5.0f,
        EWindowSizeRule SizeRule = EWindowSizeRule::UserSized);

    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static bool DestroyWindow(UObject* WorldContextObject, FText PanelName);

    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static void LoadWindow(UObject* WorldContextObject, FText PanelName);

    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static void DestroyAllWindow(UObject* WorldContextObject);

    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static int32 AddPanelToWindow(UObject* WorldContextObject,
        FText PanelName,
        FText TabName,
        UUserWidget* InWidget);

    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static bool SwitchToPanel(UObject* WorldContextObject,
        FText PanelName,
        int32 PanelIndex);

    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static bool RemovePanelFromWindow(UObject* WorldContextObject,
        FText PanelName,
        int32 PanelIndex);

    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static int32 GetPanelCount(UObject* WorldContextObject, FText PanelName);

    UFUNCTION(BlueprintCallable, Category = "CustomWindow", meta = (WorldContext = "WorldContextObject"))
    static void TestTabWindow(UObject* WorldContextObject);
};
