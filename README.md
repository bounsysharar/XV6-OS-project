k# CSE323 Operating Systems — xv6-public Kernel Enhancement

**Course:** CSE323 Operating Systems  
**Institution:** North South University  
**Base:** [mit-pdos/xv6-public](https://github.com/mit-pdos/xv6-public.git) (32-bit x86 teaching OS)

---

## Overview

This project enhances MIT's xv6-public teaching operating system with three kernel features:

1. **Dynamic Priority Scheduler with Aging** — A priority-based scheduler (0–20, higher = higher priority) with aging to prevent starvation and CPU feedback decay.
2. **Writer-Priority Read-Write Lock** — A reader-writer lock that gives priority to writers, preventing reader starvation of writers.
3. **Live Process Table + Scheduler Metrics** — A `cps` syscall and `ps` command to visualize the process table, plus per-process turnaround, run, wait, response, and priority-change metrics printed on exit.

---

## Features

| Feature | Syscalls | Files |
|---------|----------|-------|
| Dynamic Priority Scheduler | `set_priority` (23), `get_priority` (27) | `proc.h`, `proc.c`, `syscall.c`, `syscall.h`, `sysproc.c`, `user.h`, `usys.S` |
| Writer-Priority RW Lock | `rwlock_read_lock` (22), `rwlock_read_unlock` (24), `rwlock_write_lock` (25), `rwlock_write_unlock` (26) | `rwlock.h`, `rwlock.c`, `main.c` |
| Process Table (`cps`) | `cps` (28) | `proc.c`, `ps.c` |
| Scheduler Metrics | — | `proc.c`, `proc.h` |

### Test Programs
- `prioritytest.c` — Forks 3 CPU-bound processes (priorities 15, 15, 2) to demonstrate aging and CPU decay.
- `rwtest.c` — Forks 3 readers to demonstrate concurrent read-lock acquisition.
- `rwwritetest.c` — Reader holds lock, writer waits, second reader blocks (writer priority).
- `rwonlywritetest.c` — Two writers proving mutual exclusion.
- `ps.c` — Prints the live process table via `cps()`.

---

## Development Environment

- **Host:** Windows 11
- **Build/Run:** WSL Ubuntu 24.04
- **IDE:** VS Code (WSL extension)
- **Required packages:** `build-essential`, `gcc-multilib`, `qemu-system-x86`, `git`

---

## Build & Run

```bash
# 1. Install build tools (WSL Ubuntu)
sudo apt update && sudo apt install -y build-essential gcc-multilib qemu-system-x86 git

# 2. Clone xv6-public
cd ~
git clone https://github.com/mit-pdos/xv6-public.git cse323-xv6-project
cd cse323-xv6-project

# 3. Apply the patch
git apply --whitespace=fix xv6-project-v2.diff

# 4. Build and run
make clean && make qemu-nox

# Exit QEMU: Ctrl+A then X
```

### Run inside xv6 shell
```
ps
prioritytest
rwtest
rwwritetest
rwonlywritetest
```

---

## Known Bugs Fixed

1. `main.c`: `init_global_rwlock()` moved above `userinit()` and `mpmain()` (which never returns).
2. `defs.h`: Removed duplicate `change_priority` declaration.
3. `proc.h`: Fixed comment mismatch — higher numbers = higher priority (not 0 = highest).

---

## Files Modified

`Makefile`, `defs.h`, `main.c`, `proc.c`, `proc.h`, `syscall.c`, `syscall.h`, `sysproc.c`, `user.h`, `usys.S`

## Files Added

`rwlock.h`, `rwlock.c`, `prioritytest.c`, `rwtest.c`, `rwwritetest.c`, `rwonlywritetest.c`, `ps.c`

---

## Video Demo (2.5 minutes)

- 0:00–0:30: Project overview
- 0:30–0:50: Boot with `make qemu-nox`, run `ps`
- 0:50–1:35: Run `prioritytest` (aging, CPU decay, `[METRICS]`)
- 1:35–2:15: Run `rwtest`, `rwwritetest`, `rwonlywritetest`
- 2:15–2:30: GitHub repository and wrap-up
