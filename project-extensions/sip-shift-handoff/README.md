# 企业内线通话回放与值班交接系统

面向跨班次跟进未接与转接来电的需求，从追加写入的通话日志重建待办。交接清单按记录编号列出对端 SIP 地址和待处理动作，回拨确认后可重新回放核销。

**[查看核心源码 · `handover.cpp`](handover.cpp)**

[test.py](test.py) · [shift.tsv](shift.tsv)

## 快速运行

在本仓库根目录运行。环境要求：Linux、支持 C++17 的 g++ 和 Python 3。

```sh
g++ -std=c++17 -Wall -Wextra -Werror handover.cpp -o handover
./handover shift.tsv
python3 test.py
```

样例输出中只剩 `front-02`，状态为 `callback_required`。`front-01` 已转接成功。

## 验证范围

用 Python 启动独立进程重放合成日志，得到 1 条待转接和 2 条待回拨记录。追加一条回拨确认后重启，已回拨来电退出清单，其余两项继续保留。

[输入格式、接口说明与更多用法](IMPLEMENTATION.md)

## 接口与来源

接口或数据格式参考 linphone-desktop。[来源与对应版本](UPSTREAM.md)
