# 企业内线通话回放与值班交接系统

下一班接手时，需要知道哪些来电还要回拨、哪些转接尚未完成。交接程序按记录编号重放通话日志，列出对端 SIP 地址和待办动作。追加回拨确认后，再次运行即可得到更新后的清单。

## 从通话日志恢复交接清单

运行环境为 Linux、支持 C++17 的 g++ 和 Python 3。

```sh
cd project-extensions/sip-shift-handoff
g++ -std=c++17 -Wall -Wextra -Werror handover.cpp -o handover
./handover shift.tsv
python3 test.py
```

用 Python 启动独立进程重放合成日志，得到 1 条待转接和 2 条待回拨记录。追加一条回拨确认后重启，已回拨来电退出清单，其余两项继续保留。

## 实现与文档

- [查看核心源码 · handover.cpp](project-extensions/sip-shift-handoff/handover.cpp)
- [桌面客户端入口](Linphone/main.cpp) · [终端核心](Linphone/core) · [通话与账户模型](Linphone/model) · [用户界面](Linphone/view)
- [接口、输入格式与示例](project-extensions/sip-shift-handoff/IMPLEMENTATION.md)

## 开源组件与许可

Linphone Desktop 提供SIP 呼叫控制与桌面客户端。桌面客户端的公开 SDK 按构建文档初始化。`external/feature-specs` 是单独授权的测试规格。 [Linphone Desktop 固定版本](https://github.com/BelledonneCommunications/linphone-desktop/tree/2dc654d2eff6a261d4081764537ba428e1e5c36f) · [构建文档](README.upstream.md) · [许可说明](LICENSE.txt)
