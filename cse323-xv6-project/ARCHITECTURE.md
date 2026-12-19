# Architecture — CSE323 xv6 Kernel Enhancement

Three kernel features are added to stock xv6-public:

1. Dynamic Priority Scheduler with Aging
2. Writer-Priority Read-Write Lock
3. Live Process Table + Scheduler Metrics

---

## 1. Dynamic Priority Scheduler with Aging

### Design goals
- Priority-based scheduling where a **higher number = higher priority** (range 0–20).
- Aging to prevent starvation of low-priority processes.
- CPU feedback decay: a process that uses the CPU has its priority lowered so others get a turn.
- Per-process scheduling metrics reported on exit.

### Data structures (`proc.h`, `proc.c`)

New fields on `struct proc`:

| Field | Meaning |
|-------|---------|
| `priority` | Current priority, 0–20 (higher = more important) |
| `waiting_ticks` | Ticks spent RUNNABLE since last run (aging counter) |
| `priority_change_count` | How many times priority was adjusted |
| `rr_order` | Reserved for future round-robin ordering |
| `creation_time` | Tick when the process was created |
| `run_ticks` | Total ticks spent RUNNING |
| `total_wait_ticks` | Cumulative ticks spent RUNNABLE |
| `first_run_time` | Tick when the process first ran (response time) |
| `has_run` | Flag: 0 until first CPU burst |

Constants in `proc.c`:

| Constant | Value | Role |
|----------|-------|------|
| `DEFAULT_PRIORITY` | 10 | Initial priority of new processes |
| `MAX_PRIORITY` | 20 | Upper clamp |
| `MIN_PRIORITY` | 0 | Lower clamp |
| `AGING_LIMIT` | 10 | Waiting ticks before aging bumps priority |

### Scheduler algorithm (`scheduler()` in `proc.c`)

On each scheduling pass, while holding `ptable.lock`:

1. **Aging pass** — For every RUNNABLE process, increment `waiting_ticks` and `total_wait_ticks`. If `waiting_ticks >= AGING_LIMIT` and priority < 20, bump priority by 1 (print `AGING: ...`) and reset `waiting_ticks`.
2. **Selection** — Find the highest priority among RUNNABLE processes; run all processes at that priority (round-robin within the tier).
3. **Dispatch** — Switch to the chosen process, record `first_run_time` on first run, reset `waiting_ticks`, increment `run_ticks`, set state to RUNNING, then `swtch`.
4. **CPU decay** — When the process returns to RUNNABLE, if priority > 0, decrement it by 1 (print `CPU: ...`).

### Syscalls

| Number | Name | Wrapper | Behavior |
|--------|------|---------|----------|
| 23 | `set_priority` | `set_priority(int)` | Clamp to [0,20], set current proc priority, return 0 / -1 on invalid |
| 27 | `get_priority` | `get_priority(void)` | Return current proc priority |

### Metrics

On `exit()` (for PID > 2, skipping init/sh), print:

```
[METRICS] PID=%d (%s) | Turnaround=%d | Run=%d | Wait=%d | Response=%d | PrioChanges=%d
```

- Turnaround = end_ticks − creation_time
- Run = run_ticks
- Wait = total_wait_ticks
- Response = first_run_time − creation_time (0 if never ran)
- PrioChanges = priority_change_count

---

## 2. Writer-Priority Read-Write Lock

### Design goals
- Multiple readers may hold the lock concurrently.
- A writer gets exclusive access.
- **Writer priority:** once a writer is waiting, new readers block. This prevents a steady stream of readers from starving writers.

### Data structure (`rwlock.h`, `rwlock.c`)

```c
struct rwlock {
  struct spinlock lock;      // protects the fields below
  int readcount;             // active readers
  int writer_present;        // 1 if a writer holds the lock
  int writers_waiting;       // writers queued and waiting
  void *reader_chan;         // sleep channel for readers
  void *writer_chan;         // sleep channel for writers
};
```

A single global instance `global_rwlock` is initialized in `main.c` via `init_global_rwlock()` before `userinit()`/`mpmain()` (so it is ready before any scheduler or user code runs).

### Operations

| Operation | Logic |
|-----------|-------|
| `readLock` | While `writer_present > 0 || writers_waiting > 0`, sleep on `reader_chan`. Otherwise increment `readcount`. |
| `readUnlock` | Decrement `readcount`. If it reaches 0, wake `writer_chan`. |
| `writeLock` | Increment `writers_waiting`. While `readcount > 0 || writer_present`, sleep on `writer_chan`. Decrement `writers_waiting`, set `writer_present = 1`. |
| `writeUnlock` | Clear `writer_present`. If `writers_waiting == 0`, wake `reader_chan`; else wake `writer_chan` (writer priority). |

### Syscalls

| Number | Name | Wrapper |
|--------|------|---------|
| 22 | `rwlock_read_lock` | `rwlock_read_lock()` |
| 24 | `rwlock_read_unlock` | `rwlock_read_unlock()` |
| 25 | `rwlock_write_lock` | `rwlock_write_lock()` |
| 26 | `rwlock_write_unlock` | `rwlock_write_unlock()` |

---

## 3. Live Process Table + Scheduler Metrics

### `cps()` syscall (number 28)

Walks `ptable.proc` under `ptable.lock` and prints a formatted table:

```
PID	STATE	PRIO	WAIT	RUN	CHANGES	NAME
--------------------------------------------------------
...
--------------------------------------------------------
```

States: unused, embryo, sleep, runble, run, zombie. UNUSED entries are skipped.

### `ps` command

User program `ps.c` simply calls `cps()` and exits. Invoked from the xv6 shell as `ps`.

---

## Known Fixes Baked Into the Patch

1. `main.c`: `init_global_rwlock()` moved above `userinit()` and `mpmain()` (the latter never returns).
2. `defs.h`: Removed duplicate `change_priority` declaration.
3. `proc.h`: Comment corrected — higher numbers = higher priority (not 0 = highest).
