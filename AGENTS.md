# Agent Instructions

## Compilation

编译插件时使用宿主项目：
```
D:\UnRealProject\CustomWindowHost\CustomWindowHost.uproject
```

工作流程：
1. 在 `D:\GitStorage\CustomWindow` 中修改插件源码
2. 同步到 `D:\UnRealProject\CustomWindowHost\Plugins\CustomWindow`（可通过 robocopy 或手动复制）
3. 双击 `CustomWindowHost.uproject` 或在引擎中编译
