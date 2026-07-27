# CustomWindow

一个 Unreal Engine 5 插件，用于在运行时创建可自由拖拽、缩放、带标签页的 Slate 窗口。

## 依赖

- Core, CoreUObject, Engine, Slate, SlateCore, UMG

## 快速开始

1. 在 **Project Settings → Maps & Modes → GameInstance** 中设置为 `WindowInstance`
2. 在蓝图中调用 `CreateNewWindow` 创建窗口

## 蓝图 API

| 函数 | 说明 |
|------|------|
| `CreateNewWindow` | 创建新窗口，自动添加第一个面板 |
| `AddPanelToWindow` | 向已有窗口添加新标签页 |
| `SwitchToPanel` | 切换到指定索引的标签页 |
| `RemovePanelFromWindow` | 移除指定标签页 |
| `DestroyWindow` | 销毁指定窗口 |
| `DestroyAllWindow` | 销毁所有窗口 |
| `LoadWindow` | 加载/显示窗口 |
| `GetPanelCount` | 获取窗口面板数量 |

## 窗口配置

- **尺寸规则**: Fixed / Autosized / UserSized
- 支持关闭按钮、置顶、自定义标题、边框间距

## 兼容性

UE 5.2 - 5.4

## 作者

Mr_Joker
