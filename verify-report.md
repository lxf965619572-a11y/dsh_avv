# AV 验证报告 — 20260821-182539-6d72a7

- 仓库/分支: `dsh_avv` / `main`
- 提交范围: `(新分支/全量)` → `6cb45411d9aa`
- 判定级别: **HIL** ｜ 结果: **ALL_PASS**

> ⚠️ 全部判据通过 | 共 2 次修复尝试 | 最后修复分支: auto-verify/main/6cb45411/run-20260821-182539-6d72a7-fix-002

## 变更差异

文件 4 个，+21 / -0 行

| 状态 | 文件 | +行 | -行 |
|---|---|---|---|
| A | `src/driver/uart.c` | 5 | 0 |
| A | `src/heartbeat.c` | 5 | 0 |
| A | `src/main.c` | 6 | 0 |
| A | `src/scheduler.c` | 5 | 0 |

## 受影响模块（影响矩阵）

- **app**: `src/main.c`
- **driver**: `src/driver/uart.c`
- **heartbeat**: `src/heartbeat.c`
- **scheduler**: `src/scheduler.c`

## 构建结果

- builder: `mock` ｜ 耗时 0.01s ｜ ✅ 成功
- 制品 `build/firmware.bin` sha256=`371edbbbe50dea50…`

```text
mock build: 5 个源文件哈希完成
```

## 验证执行状态

- [x] Git 变更感知与隔离检出（一次性 worktree，不触碰开发分支）
- [x] 差异分析与影响模块映射
- [x] 构建流水线（模拟构建器）
- [x] 硬件在环执行（模拟器模式）
- [x] 接口采集与判据判定
- [x] 证据写回隔离分支

## 🤖 Agent 修复历史

共 2 次修复尝试：

| 序号 | 触发条件 | 动作 | 文件 | 说明 | 修复分支 |
|---|---|---|---|---|---|
| 1 | JUDGE_FAILED | replace_file | `src/heartbeat.c` | 将 HEARTBEAT_PERIOD_MS 从 87 修改为 100，使心跳周期满足 100ms ± 15ms 的要求 | `auto-verify/main/6cb45411/run-20260821-182539-6d72a7-fix-001` |
| 2 | JUDGE_FAILED | replace_file | `src/scheduler.c` | 将 TASK_PERIOD_MS 从 30 修改为 50，使任务周期满足期望值 50ms ± 15ms 的要求。 | `auto-verify/main/6cb45411/run-20260821-182539-6d72a7-fix-002` |

## 判据结果

| 规则 | 层级 | 结果 | 详情 |
|---|---|---|---|
| heartbeat-presence | L0 | ✅ | 通道 serial0 在 1.0s 内出现 11 帧 |
| heartbeat-crc | L0 | ✅ | CRC 校验: 20 帧全部通过 |
| task-heartbeat-presence | L0 | ✅ | 通道 serial1 在 1.0s 内出现 21 帧 |
| heartbeat-period | L1 | ✅ | 周期 100ms ± 15ms, 19 个间隔通过 |
| task-period | L1 | ✅ | 周期 50ms ± 15ms, 39 个间隔通过 |
| can-status-presence | L1 | ✅ | 通道 can0 在 0.5s 内出现 11 帧 |

## 环境指纹

- host: `DESKTOP-1S03SMD`
- python: `3.14.6`
- platform: `Windows-11-10.0.26200-SP0`
- git: `git version 2.55.0.windows.4`
- builder: `mock`
- avv: `0.1.0`

---
*由 AV Agent 自动生成；本分支仅存放验证产物，请勿手工修改。*
