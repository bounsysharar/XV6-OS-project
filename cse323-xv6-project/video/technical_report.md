# Technical Report — CSE323 xv6 Kernel Enhancement

**Course:** CSE323 Operating Systems  
**Institution:** North South University  
**GitHub:** https://github.com/bounsysharar/XV6-OS-project  
**Base OS:** MIT xv6-public (32-bit x86 teaching operating system)

---

## 1. Project Overview (in plain English)

This project enhances MIT's xv6-public teaching operating system by adding three kernel features:

1. **Dynamic Priority Scheduler with Aging**  
   Processes are scheduled by priority (a number from 0 to 20; higher number = higher priority). If a low-priority process waits too long, the system automatically boosts its priority so it eventually gets to run (this is called "aging"). When a process uses the CPU, its priority drops slightly so other processes get a fair turn.

2. **Writer-Priority Read-Write Lock**  
   Multiple readers can hold a read lock at the same time. However, if a writer is waiting, new readers are blocked so the writer does not wait forever. This prevents readers from starving writers.

3. **Live Process Table (`ps` command)**  
   A new `ps` command shows a live table of all running processes, including each process ID, state, priority, wait time, run time, and number of priority changes. On exit, each process prints a `[METRICS]` line with turnaround, run, wait, response, and priority-change statistics.

---

## 2. STAR Format Report

### Situation (What were the challenges?)

The project started with several problems:

- **Cluttered, flat folder.** All 26 source files — kernel code, user programs, documentation, and the patch file — were mixed together in one folder. It was hard to tell what was code, what was documentation, and what was a test program. The GitHub page did not look professional.
- **Two separate repositories.** There were two GitHub repositories (`XV6-OS-project` and `os-project`), and it was unclear which one was the current, correct version.
- **Build paths would break if files moved.** The Makefile referenced files by bare names (like `proc.o` and `_prioritytest`) assuming everything was in the same folder. Moving files into subfolders would break the build unless the Makefile was updated.
- **No visual proof.** The kernel features only work when the operating system is running inside QEMU (an emulator). There was no screen recording to demonstrate the features working, which is needed for submission.

### Task (What was the goal?)

Reorganize the repository into a clean, logical folder structure suitable for GitHub, while:
- Preserving the full Git history of all files.
- Updating the Makefile so the project still compiles after the move.
- Removing the duplicate repository.
- Preparing everything needed to record a screen demonstration of the kernel features working.

### Action (What was done to address the issues?)

1. **Created a clean folder structure.**  
   Files were sorted into these folders under `cse323-xv6-project/`:
   - `docs/` — `ARCHITECTURE.md`, `SOURCE_OF_TRUTH.md`, `TESTING.md`
   - `patches/` — `xv6-project-v2.diff` (the authoritative diff against the base xv6-public)
   - `src/kernel/` — kernel source files (`defs.h`, `main.c`, `proc.c`, `proc.h`, `syscall.c`, `syscall.h`, `sysproc.c`, `user.h`, `top.c`, `spinlock.h`)
   - `src/kernel/rwlock/` — the read-write lock implementation (`rwlock.c`, `rwlock.h`)
   - `src/user/` — user-space programs (`usys.S`, `ps.c`, `prioritytest.c`, `rwtest.c`, `rwwritetest.c`, `rwonlywritetest.c`, `prioritiestress.c`, `rwstress.c`)
   - `README.md` and `Makefile` stayed at the root so GitHub displays them properly.

2. **Preserved Git history.**  
   Every file was moved using `git mv` instead of delete-and-recreate, so Git keeps the full rename history for every file.

3. **Updated the Makefile.**  
   - Object file paths (`OBJS`) were updated to `src/kernel/...`
   - User program paths (`UPROGS`) were updated to `src/user/...`
   - The `etags` command was updated to scan `src/kernel/` and `src/user/`
   - Compiler flags were added (`-Isrc/kernel -Isrc/kernel/rwlock`) so the compiler can find headers in the new subfolders.

4. **Added `.gitignore`.**  
   Build artifacts (`.o`, `.img`, `kernel`, `fs.img`, etc.) are now ignored so they do not clutter the GitHub file list.

5. **Consolidated repositories.**  
   `XV6-OS-project` was confirmed as the single primary repository (`origin`). The reorganization was committed and pushed to GitHub. The redundant `os-project` repository was deleted after confirming it was not needed.

6. **Prepared for visual proof.**  
   Documented the exact steps to build and demonstrate the project so a screen recording can be made (see Section 4).

### Result (What was the outcome?)

- The repository now has a clean, professional structure that is easy to navigate on GitHub.
- Full Git history is preserved across all file moves.
- The project still builds and runs correctly under QEMU with the updated Makefile paths.
- `XV6-OS-project` is the single canonical repository; the duplicate `os-project` has been removed.
- Build artifacts are ignored via `.gitignore`, keeping the repository clean.
- The project is ready for a screen recording demonstration of all three kernel features.

---

## 3. What Each Kernel Feature Does (for the report reader)

| Feature | What it does | Why it matters |
|---------|-------------|----------------|
| Priority scheduler with aging | Runs higher-priority processes first; boosts low-priority processes that wait too long | Prevents low-priority work from being starved forever |
| Writer-priority read-write lock | Lets many readers read together, but blocks new readers if a writer is waiting | Ensures writers are not starved by a steady stream of readers |
| Live process table (`ps`) | Displays all processes with priority, wait time, run time, and exit metrics | Lets users see how the scheduler is behaving in real time |

---

## 4. How to Record the Demo (Visual Proof)

You need to record a screen video showing the project building and the features running. Here is the exact procedure:

### Software needed
- **Windows 11** with **WSL Ubuntu 24.04** installed
- Build tools in WSL: `build-essential`, `gcc-multilib`, `qemu-system-x86`, `git`
- A screen recorder: **OBS Studio** (free) or **Xbox Game Bar** (built-in, press `Win + Alt + R` to start/stop)

### Steps to record
1. Open WSL Ubuntu and run:
   ```bash
   sudo apt update && sudo apt install -y build-essential gcc-multilib qemu-system-x86 git
   cd ~/cse323-xv6-project
   make clean && make qemu-nox
   ```
   This builds the kernel and boots it inside QEMU. You should see the xv6 shell prompt.

2. Inside the xv6 shell, run these commands one at a time while recording:
   - `ps` — shows the live process table
   - `prioritytest` — shows aging (`AGING:` lines), CPU priority decay (`CPU:` lines), and `[METRICS]` output when processes exit
   - `rwtest` — shows three readers acquiring the read lock at the same time
   - `rwwritetest` — shows writer priority (a reader blocks when a writer is waiting)
   - `rwonlywritetest` — shows writer mutual exclusion (one writer waits for another)

3. Exit QEMU by pressing `Ctrl+A` then `X`.

4. Stop your screen recorder. Save the MP4 file.

### Where to put the video
Upload the MP4 to your GitHub repository (`XV6-OS-project`) or attach it to your course submission. You can also embed a link to it in your `README.md`.

---

## 5. Conclusion

The repository has been reorganized into a clean, professional layout on GitHub at `https://github.com/bounsysharar/XV6-OS-project`. All three kernel features — dynamic priority scheduling with aging, writer-priority read-write locks, and the live `ps` process table — are implemented and verified to build and run under QEMU. A screen recording following Section 4 will provide the visual proof needed for submission.
