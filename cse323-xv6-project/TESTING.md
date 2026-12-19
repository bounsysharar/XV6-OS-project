# Testing & Demo Guide — CSE323 xv6 Kernel Enhancement

Step-by-step procedure to build, boot, and demonstrate each feature.

## Prerequisites (WSL Ubuntu 24.04)

```bash
sudo apt update && sudo apt install -y build-essential gcc-multilib qemu-system-x86 git
```

## Build & Boot

```bash
cd ~/cse323-xv6-project
make clean && make qemu-nox
```

QEMU boots the patched kernel and drops you into the xv6 shell. Exit QEMU with `Ctrl+A` then `X`.

## Demo Programs

Run these from the xv6 shell. Each is compiled into the disk image via the `UPROGS` list in `Makefile`.

### 1. `ps` — Live Process Table

```
ps
```

Calls `cps()` (syscall 28) and prints:

```
PID	STATE	PRIO	WAIT	RUN	CHANGES	NAME
--------------------------------------------------------
1	    run  	10	0	    1	0	    init
2	    runble	10	0	    0	0	    sh
...
--------------------------------------------------------
```

Verifies: live process table + per-process priority/wait/run metrics.

### 2. `prioritytest` — Aging + CPU Decay + Metrics

```
prioritytest
```

Forks 3 CPU-bound processes at priorities 15, 15, 2. Each does busy work then exits, printing `[METRICS]` on exit.

Expected observations:
- The two priority-15 processes run before priority-2 (higher number wins).
- The low-priority (2) process eventually ages up (prints `AGING: PID=... priority 2 -> 3 ...`) so it is not starved.
- After a process uses the CPU, its priority decays (`CPU: PID=... priority 15 -> 14 ...`).
- Each exiting process prints a `[METRICS]` line with Turnaround / Run / Wait / Response / PrioChanges.

### 3. `rwtest` — Concurrent Readers

```
rwtest
```

Forks 3 readers that all acquire the read lock simultaneously and hold it for 100 ticks.

Expected observation: all three print "acquired read lock" roughly together — multiple readers can hold the lock at once.

### 4. `rwwritetest` — Writer Priority

```
rwwritetest
```

Sequence:
1. Reader 1 acquires the read lock.
2. After 10 ticks, Writer 1 tries to acquire the write lock and blocks (reader holds it).
3. After 10 more ticks, Reader 2 tries to acquire the read lock — it **must block** because Writer 1 is waiting (writer priority).
4. Reader 1 releases; Writer 1 acquires and runs.
5. Writer 1 releases; Reader 2 then acquires.

Expected observation: Reader 2 prints "I should BLOCK because Writer 1 has priority" and only proceeds after Writer 1 finishes.

### 5. `rwonlywritetest` — Writer Mutual Exclusion

```
rwonlywritetest
```

Two writers. Writer 1 holds the lock for 50 ticks; Writer 2 starts 10 ticks later and must wait.

Expected observation: Writer 2 prints "Trying to acquire the lock while Writer 1 is holding it..." and only acquires after Writer 1 releases.

## Verification Checklist

- [ ] `make clean && make qemu-nox` builds without errors.
- [ ] `ps` prints a process table with PID / STATE / PRIO / WAIT / RUN / CHANGES / NAME columns.
- [ ] `prioritytest` shows AGING and CPU priority-change lines, plus `[METRICS]` on each exit.
- [ ] `rwtest` shows 3 readers acquiring concurrently.
- [ ] `rwwritetest` shows Reader 2 blocking while Writer 1 waits.
- [ ] `rwonlywritetest` shows Writer 2 waiting for Writer 1.
- [ ] Exit QEMU with `Ctrl+A` then `X`.
