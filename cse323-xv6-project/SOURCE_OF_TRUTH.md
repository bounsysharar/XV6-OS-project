# Source of Truth — CSE323 xv6 Kernel Enhancement

This document declares what is canonical for this project and how to reproduce it.

## Canonical Base

| Item | Value |
|------|-------|
| Base repository | https://github.com/mit-pdos/xv6-public.git |
| Base name | xv6-public (MIT PDOS 32-bit x86 teaching OS) |
| Clone target | `cse323-xv6-project` |
| Architecture | 32-bit x86 (`-m32`) |
| Host environment | Windows 11 + WSL Ubuntu 24.04 |
| Emulator | QEMU (`qemu-system-x86`, `make qemu-nox`) |

No separate VirtualBox / VMware VM is required. QEMU is the virtual machine that boots the patched xv6 kernel.

## Source of Truth for Changes

All kernel and user-space modifications are captured in a single patch file:

```
cse323-xv6-project/xv6-project-v2.diff
```

This diff is the **source of truth** for what differs from stock xv6-public. `README.md` is a human-readable summary; the diff is authoritative.

## Reproduction Procedure

```bash
# 1. Install build tools (WSL Ubuntu 24.04)
sudo apt update && sudo apt install -y build-essential gcc-multilib qemu-system-x86 git

# 2. Clone the canonical base
cd ~
git clone https://github.com/mit-pdos/xv6-public.git cse323-xv6-project
cd cse323-xv6-project

# 3. Apply the source-of-truth patch
git apply --whitespace=fix xv6-project-v2.diff

# 4. Build and run under QEMU
make clean && make qemu-nox
# Exit QEMU: Ctrl+A then X
```

## File Inventory

### Files Modified (stock xv6-public)

| File | Purpose of change |
|------|-------------------|
| `Makefile` | Add `rwlock.o` to OBJS; drop `-Werror` from CFLAGS/mkfs; add 5 new user programs to UPROGS |
| `defs.h` | Add `struct rwlock` forward decl; declare `set_priority`, `change_priority`, `get_priority`, `cps` |
| `main.c` | Call `init_global_rwlock()` before `userinit()`/`mpmain()`; include `rwlock.h` |
| `proc.c` | Add priority/metrics fields init in `allocproc`; `change_priority`/`set_priority`/`get_priority`; aging + priority decay in `scheduler`; `cps()`; `[METRICS]` print in `exit()` |
| `proc.h` | Add `priority`, `waiting_ticks`, `priority_change_count`, `rr_order`, `creation_time`, `run_ticks`, `total_wait_ticks`, `first_run_time`, `has_run` to `struct proc` |
| `syscall.c` | Register 7 new syscalls in the syscall table |
| `syscall.h` | Define syscall numbers 22–28 |
| `sysproc.c` | Implement `sys_set_priority`, `sys_rwlock_*`, `sys_get_priority`, `sys_cps` |
| `user.h` | Declare the 7 new user-space wrappers |
| `usys.S` | Emit `SYSCALL(...)` entries for the 7 new syscalls |

### Files Added (new)

| File | Purpose |
|------|---------|
| `rwlock.h` | `struct rwlock` definition and function declarations |
| `rwlock.c` | Writer-priority read-write lock implementation + `global_rwlock` |
| `prioritytest.c` | Demo: aging + CPU feedback decay + `[METRICS]` |
| `rwtest.c` | Demo: 3 concurrent readers |
| `rwwritetest.c` | Demo: writer priority over a waiting second reader |
| `rwonlywritetest.c` | Demo: writer mutual exclusion |
| `ps.c` | `ps` command: calls `cps()` to print live process table |

## Version Notes

- The diff was generated against `mit-pdos/xv6-public` HEAD at the time of authoring. If the base repo advances, re-apply the diff to a fresh clone of the same base to avoid context drift.
- Two known fixes are baked into the patch (see README "Known Bugs Fixed"): `init_global_rwlock()` ordering in `main.c`, removal of a duplicate `change_priority` declaration in `defs.h`, and a `proc.h` comment correction (higher number = higher priority).
