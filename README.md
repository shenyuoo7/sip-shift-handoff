# 企业内线通话回放与值班交接系统

Linphone Desktop 提供账户、呼叫控制和通话界面。值班交接扩展读取离线通话事件，恢复待回拨和待转接清单。

## 系统源码

系统采用 [linphone-desktop](https://github.com/BelledonneCommunications/linphone-desktop/tree/2dc654d2eff6a261d4081764537ba428e1e5c36f) 的源码快照，点击下列目录或文件即可查看实现。

- [桌面客户端入口](Linphone/main.cpp)
- [终端核心](Linphone/core)
- [通话与账户模型](Linphone/model)
- [用户界面](Linphone/view)

[原工程构建与运行说明](README.upstream.md)

## 本仓库扩展

**[查看核心源码 · `handover.cpp`](project-extensions/sip-shift-handoff/handover.cpp)**

[扩展说明、输入样例及运行步骤](project-extensions/sip-shift-handoff/README.md)。运行其中命令前，将当前目录切换到 `project-extensions/sip-shift-handoff`。

桌面客户端的 SDK 和可选依赖使用 Git 子模块。`external/feature-specs` 指向上游的私有测试规格，构建公开组件请按原文档选择所需的公开子模块。

