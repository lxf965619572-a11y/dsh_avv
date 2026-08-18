# AV 验证报告 — 20260818-190348-4a4151

- 仓库/分支: `dsh_avv` / `main`
- 提交范围: `(新分支/全量)` → `6cb45411d9aa`
- 判定级别: **STATIC_ONLY** ｜ 结果: **FIX_LOOP_ENDED**

> ⚠️ 未进入判定阶段 | 共 3 次修复尝试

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

- builder: `mock` ｜ 耗时 0.00s ｜ ❌ 失败

```text
未完成构建
```

## 验证执行状态

- [x] Git 变更感知与隔离检出（一次性 worktree，不触碰开发分支）
- [x] 差异分析与影响模块映射
- [x] 构建流水线（模拟构建器）
- [x] 硬件在环执行（模拟器模式）
- [ ] 接口采集与判据判定
- [x] 证据写回隔离分支

## 🤖 Agent 修复历史

共 3 次修复尝试：

| 序号 | 触发条件 | 动作 | 文件 | 说明 | 修复分支 |
|---|---|---|---|---|---|
| 1 | JUDGE_FAILED | replace_file | `src/heartbeat.c` | 心跳周期宏定义错误，期望100ms，实际定义87ms导致观测值偏离。同时src/scheduler.c中的TASK_PE | `auto-verify/main/6cb45411/run-20260818-190348-4a4151-fix-001` |
| 2 | JUDGE_FAILED | replace_file | `src/scheduler.c` | 任务周期宏定义错误，应为50ms，当前为30ms导致观测间隔异常 | `auto-verify/main/6cb45411/run-20260818-190348-4a4151-fix-002` |
| 3 | JUDGE_FAILED | no_fix | `` | LLM 调用异常: The read operation timed out | `` |

## 环境指纹

- host: `DESKTOP-1S03SMD`
- python: `3.14.6`
- platform: `Windows-11-10.0.26200-SP0`
- git: `git version 2.55.0.windows.4`
- builder: `mock`
- avv: `0.1.0`

---
*由 AV Agent 自动生成；本分支仅存放验证产物，请勿手工修改。*
