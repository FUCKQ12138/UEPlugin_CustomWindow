# CustomWindow

一个 Unreal Engine 5 运行时插件，将 UMG UserWidget 显示为 Slate 多标签页窗口。

## 功能

- **多 Tab 合并** — 所有 `CreateNewWindow` 调用合并到同一个窗口的多个 Tab
- **原生初始化** — 所有 Widget 始终在 Slate 层级树中，非活跃 Tab 使用 Visibility Hidden（持续 Tick，不渲染），无初始化延迟
- **原生 Slate 控件** — 无 FTabManager/SDockTab 依赖，纯 SOverlay + SHorizontalBox 实现
- **自动清理** — PIE 退出时自动销毁所有窗口，AllWindows 全量追踪 + DestroyWindowImmediately 同步销毁
- **GC 安全** — 窗口关闭事件回调在 DestroyAllWindow 中先 Clear 再销毁，避免 Shutdown 中引用失效

## 依赖

- Core, CoreUObject, Engine, Slate, SlateCore, UMG

## 快速开始

1. 将 `GameInstance` 设置为 `WindowInstance`（Project Settings → Maps & Modes）
2. 在蓝图中调用 `CreateNewWindow(Instance, Widget, PanelName, Size, IsTopWindow)` 创建标签页
3. 多次调用自动合并到同一个窗口的不同 Tab

> **注意：** 此版本第一个参数为 `UGameInstance* Instance`（非 `WorldContextObject`），与主分支 v2.0 不兼容。

## 蓝图 API

| 函数 | 说明 |
|------|------|
| `CreateNewWindow(Instance, Widget, PanelName, Size, IsTopWindow)` | 创建/添加标签页 |
| `DestroyWindow(Instance, PanelName)` | 按名称关闭指定 Tab |
| `DestroyAllWindow(Instance)` | 销毁所有窗口和 Tab |
| `LoadWindow(Instance, PanelName, Size)` | 恢复/切换到指定 Tab |

## 版本历史

- **2.1** — 基于历史 API（`UGameInstance*`）的多 Tab 合并实现；SOverlay + Visibility 控制，所有 Widget 持续 Tick 保证初始化完整
- **2.0** — 多 Tab 合并到同一窗口（WorldContext 签名），PIE 自动清理，UPROPERTY 生命周期管理
- **1.2** — 基础多窗口支持，手动 Tab 栏
- **1.1** — 初始版本

## 兼容性

UE 5.4

## 作者

Mr_Joker
