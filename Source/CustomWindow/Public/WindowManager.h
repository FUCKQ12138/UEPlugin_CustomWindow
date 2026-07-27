#pragma once

#include "CoreMinimal.h"
#include "WindowManager.generated.h"

UENUM(BlueprintType)
enum class EWindowSizeRule : uint8
{
    FixedSize  UMETA(DisplayName = "Fixed Size"),
    Autosized  UMETA(DisplayName = "Autosized"),
    UserSized  UMETA(DisplayName = "User Sized"),
};

USTRUCT(BlueprintType)
struct FWindowInfo
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CustomWindow")
    FVector2D Size = FVector2D(1280, 720);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CustomWindow")
    bool HasClose = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CustomWindow")
    bool IsTop = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CustomWindow")
    FString TitleName = TEXT("Empty");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CustomWindow")
    float WindowBorderMargin = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CustomWindow")
    EWindowSizeRule WindowSizingRule = EWindowSizeRule::Autosized;

    FWindowInfo() {}

    FWindowInfo(FVector2D InSize, bool bInHasClose, bool bInIsTop, FString InTitleName, EWindowSizeRule InSizeRule, float InBorderSize)
        : Size(InSize), HasClose(bInHasClose), IsTop(bInIsTop), TitleName(MoveTemp(InTitleName)), WindowBorderMargin(InBorderSize), WindowSizingRule(InSizeRule)
    {}
};

struct FWindowEntry;
class UUserWidget;

UCLASS()
class CUSTOMWINDOW_API UWindowManager : public UObject
{
    GENERATED_BODY()

public:
    bool CreateWindow(const FString& WindowName, UUserWidget* Widget, const FWindowInfo& Info);
    int32 AddPanelToWindow(const FString& WindowName, const FString& TabName, UUserWidget* Widget);
    bool SwitchToPanel(const FString& WindowName, int32 PanelIndex);
    bool RemovePanelFromWindow(const FString& WindowName, int32 PanelIndex);
    bool DestroyWindow(const FString& WindowName);
    void DestroyAllWindows();
    int32 GetPanelCount(const FString& WindowName) const;
    int32 FindPanelIndexByTabName(const FString& TabName) const;

private:
    FWindowEntry* FindEntry(const FString& WindowName);
    void RemoveEntry(const FString& WindowName);
    void RebuildMainLayout(FWindowEntry* Entry);

    TMap<FString, TSharedPtr<FWindowEntry>> Windows;

    UPROPERTY()
    TArray<UUserWidget*> WidgetRefs;

    TArray<FString> TabTitles;
};
