# Features

## v1 (core)

### Scheduling
- Static task control blocks and user-supplied stacks (no malloc)
- Fixed priorities, `RTOS_MAX_PRIORITIES` configurable
- Round-robin between equal priorities (time slice in ticks, `RTOS_TIME_SLICE`)
- Coop or preemptive, selected by `RTOS_COOP` / `RTOS_PREEMPTIVE`
- Task states: READY, RUNNING, BLOCKED, SUSPENDED
- Idle task (with `RTOS_IDLE_HOOK` for user code)
- `RTOS_task_create`, `RTOS_task_yield`, `RTOS_task_suspend`, `RTOS_task_resume`, `RTOS_task_exit`
- Returning from a task entry function calls `RTOS_task_exit`

### Time
- Tick counter with fixed width (`RTOS_tick_t`), wraparound-safe comparisons
- `RTOS_get_ticks()`
- `RTOS_delay(ticks)` and `RTOS_delay_until(&last_wake, period)`
- Timeout parameter on all blocking calls (`RTOS_NO_WAIT`, `RTOS_WAIT_FOREVER`)

### Synchronisation
- Binary and counting semaphore
- Mutex (with priority inheritance, or documented as not having it)
- Fixed-size queue (static buffer, item size and length set at creation)
- ISR-safe variants for give / send (`_from_isr`), never blocking

### Concurrency
- Critical sections provided by ADDONS (`RTOS_ENTER_CRITICAL` / `RTOS_EXIT_CRITICAL`)
- Scheduler lock / unlock
- Single core only
- `RTOS_tick()` is the only required ISR hook; switches are requested via the port's pend function

### Safety and debug
- `RTOS_status` return codes on every API
- `RTOS_ASSERT` (overridable through config)
- Stack overflow detection (canary check on context switch) and `RTOS_stack_high_water()`
- Hooks: idle, tick, stack overflow, error

### Build and port
- Defaults via `#ifndef`, overridable by `USER_CONFIG`
- Compile-time config validation (`#error` on contradictory options)
- Port interface: context switch, initial frame setup, request switch, start first task, interrupt enable/disable, word type, frame size, stack alignment
- Atomics and critical sections auto-detected (C11 / GCC), or provided by the port
- `RTOS_VERSION_MAJOR/MINOR/PATCH`
- Host port (Linux/Windows) for testing scheduler logic without hardware

## Non-goals
- Dynamic allocation
- SMP
- MMU / MPU / memory protection
- Dynamic loading of tasks
- Networking or filesystem

# Roadmap

## v1.1 (usability)
- Software timers (one-shot and periodic, run from a timer task or tick context)
- Task notifications (cheap per-task signal / counter)
- Task names and a `RTOS_task_info()` query
- Context-switch trace hook

## v1.2 (richer IPC)
- Event flags / groups
- Recursive mutex
- Message buffers (variable-length)
- Queue sets or `select`-style waiting on multiple objects

## v1.3 (diagnostics)
- Runtime stats: CPU usage per task, context-switch counts
- Per-task stack usage report
- Optional lightweight trace buffer (ring buffer, static)

## v2 (platform features)
- Tickless idle and low-power sleep hook
- Optional MPU port support for per-task memory regions
- Optional SMP, treated as a redesign of the locking model
- Time-slice and priority tuning at runtime (`RTOS_task_set_priority`)
- Deadline / rate-monotonic helpers

# Suggested build order
1. Types, config defaults, port interface header (stubbed)
2. Host port and TCB / stack setup, so a task can start
3. Coop scheduler with yield, then idle task
4. Tick, delay, timeouts
5. Preemptive switching through the port's pend function
6. Critical sections and atomics
7. Semaphore, then mutex, then queue
8. Stack check, hooks, assert
9. Real ports (ARM Cortex-M, x86), then tests on hardware