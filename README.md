# CustomWindow

一个 Unreal Engine 5 运行时插件，将 UMG UserWidget 显示为 Slate 多标签页窗口。

## 功能

- **多 Tab 合并** — 所有 `CreateNewWindow` 调用合并到同一个默认窗口
- **原生拖拽分离** — Tab 可拖出变成独立浮动窗口，可拖回合并（基于 FTabManager）
- **无标题栏** — 窗口无系统标题栏，纯 tab 栏管理
- **关闭/最小化/最大化** — 窗口顶部标题栏提供标准窗口控制
- **自动清理** — PIE 退出时自动销毁窗口，无内存泄漏

## 依赖

- Core, CoreUObject, Engine, Slate, SlateCore, UMG

## 快速开始

1. 将 `GameInstance` 设置为 `WindowInstance`（Project Settings → Maps & Modes）
2. 在蓝图中调用 `CreateNewWindow(PanelName, Widget, Size, ...)` 创建标签页
3. 多次调用自动合并到同一个窗口的不同 Tab

## 蓝图 API

| 函数 | 说明 |
|------|------|
| `CreateNewWindow` | 创建/添加标签页到默认窗口 |
| `DestroyWindow` | 销毁默认窗口 |
| `DestroyAllWindow` | 销毁所有窗口 |
| `LoadWindow` | 按标签名切换到指定 Tab |
| `AddPanelToWindow` | 向默认窗口添加新 Tab |
| `SwitchToPanel` | 按索引切换到指定 Tab |
| `RemovePanelFromWindow` | 移除指定索引的 Tab |
| `GetPanelCount` | 获取 Tab 数量 |

## 版本历史

- **2.0** — FTabManager 原生拖拽 Tab，多标签合并，PIE 自动清理
- **1.2** — 基础多窗口支持，手动 Tab 栏

## 兼容性

UE 5.4

## 作者

Mr_Joker
