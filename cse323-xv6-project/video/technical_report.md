# Technical Report — CSE323 xv6 Kernel Enhancement

**GitHub:** https://github.com/bounsysharar/XV6-OS-project

---

## STAR Summary

### Situation
The CSE323 xv6 kernel enhancement project was initially developed as a flat directory containing 26 source files mixed together — kernel headers, kernel implementations, user-space test programs, documentation Markdown files, and the authoritative patch file (`xv6-project-v2.diff`) all lived in the same root folder with no separation of concerns. This made the repository difficult to navigate on GitHub and did not present a professional structure for a course submission. Additionally, there were two separate GitHub repositories (`XV6-OS-project` and `os-project`) associated with the work, creating confusion about which was the canonical source of truth.

### Task
Reorganize the repository into a clean, logical folder structure suitable for GitHub, while preserving full Git history, updating all build paths so the project still compiles, removing redundant repositories, and producing visual proof (screen recording) of the kernel features working under QEMU.

### Action
1. Created a logical folder hierarchy under `cse323-xv6-project/`:
   - `docs/` — `ARCHITECTURE.md`, `SOURCE_OF_TRUTH.md`, `TESTING.md`
   - `patches/` — `xv6-project-v2.diff` (the authoritative diff against `mit-pdos/xv6-public`)
   - `src/kernel/` — kernel sources (`defs.h`, `main.c`, `proc.c`, `proc.h`, `syscall.c`, `syscall.h`, `sysproc.c`, `user.h`, `top.c`, `spinlock.h`)
   - `src/kernel/rwlock/` — the writer-priority read-write lock implementation (`rwlock.c`, `rwlock.h`)
   - `src/user/` — user-space programs and wrappers (`usys.S`, `ps.c`, `prioritytest.c`, `rwtest.c`, `rwwritetest.c`, `rwonlywritetest.c`, `prioritiestress.c`, `rwstress.c`)
   - `README.md` and `Makefile` kept at the project root for GitHub rendering and builds

2. Preserved Git history by using `git mv` for every file relocation, ensuring commit history and file rename tracking remained intact.

3. Updated the Makefile to reflect the new layout:
   - `OBJS` objects prefixed with `src/kernel/` (and `src/kernel/rwlock/rwlock.o`)
   - `UPROGS` user programs prefixed with `src/user/`
   - `etags` command updated to scan `src/kernel/` and `src/user/`
   - Compiler/assembler flags added `-Isrc/kernel -Isrc/kernel/rwlock` so includes resolve correctly

4. Added `.gitignore` to exclude build artifacts (`*.o`, `*.img`, `kernel`, `fs.img`, etc.) from version control.

5. Consolidated repositories: verified `XV6-OS-project` (`https://github.com/bounsysharar/XV6-OS-project.git`) as the primary `origin`, committed and pushed the reorganization. The redundant `os-project` repository was removed from GitHub after confirming its contents were not needed.

6. Prepared for visual proof: documented the build and demo procedure (`make clean && make qemu-nox`, then run `ps`, `prioritytest`, `rwtest`, `rwwritetest`, `rwonlywritetest` inside xv6) for screen recording with OBS Studio or Xbox Game Bar on Windows 11 + WSL Ubuntu 24.04.

### Result
- The repository now has a clean, navigable structure that looks professional on GitHub.
- Full Git history is preserved across all file moves (`git mv` rename tracking).
- The project still builds and runs correctly under QEMU with the updated Makefile paths.
- `XV6-OS-project` is established as the single canonical repository; the duplicate `os-project` has been deleted.
- Build artifacts are ignored via `.gitignore`, keeping the GitHub file list clean.
- A screen recording can now be captured demonstrating all three kernel features (dynamic priority scheduler with aging, writer-priority read-write lock, and live process table with scheduler metrics) for submission.

---

## Detailed STAR Breakdown

### Situation (Challenges Faced)

**Challenge 1 — Flat, cluttered repository layout.**  
All 26 project files (kernel sources, user programs, documentation, and the patch file) were in a single directory. On GitHub, this made it hard to distinguish source code from docs and test programs, and it did not follow conventional open-source project structure.

**Challenge 2 — Duplicate repositories.**  
Two GitHub repositories existed (`XV6-OS-project` and `os-project`), creating ambiguity about which one contained the current, correct version of the project.

**Challenge 3 — Build path coupling.**  
The Makefile referenced object files and user programs by bare filenames (e.g., `proc.o`, `_prioritytest`) assuming everything lived in the same directory. Moving files into subfolders would break the build unless the Makefile was updated.

**Challenge 4 — No visual proof of functionality.**  
The kernel enhancements (priority scheduler with aging, RW lock, process table metrics) could only be verified by running under QEMU. There was no recorded demonstration suitable for submission.

### Task (What Was Being Done Previously)

Previously, the work involved:
- Implementing three kernel features on top of MIT's xv6-public teaching OS: (1) a dynamic priority scheduler with aging and CPU feedback decay, (2) a writer-priority read-write lock, and (3) a live process table (`cps` syscall) with per-process scheduler metrics printed on exit.
- Maintaining the project as a patch (`xv6-project-v2.diff`) against `mit-pdos/xv6-public`.
- Documenting build, run, and test procedures in `README.md`, `ARCHITECTURE.md`, `SOURCE_OF_TRUTH.md`, and `TESTING.md`.
- Managing two GitHub repositories without a clear primary.

### Action (What Was Done to Address the Issue)

1. **Folder restructuring.** Created `docs/`, `patches/`, `src/kernel/`, `src/kernel/rwlock/`, and `src/user/` directories and moved every file into its appropriate location using `git mv` to preserve history.

2. **Makefile updates.** Rebased `OBJS`, `UPROGS`, and `etags` to the new paths and added include flags so the compiler finds headers in `src/kernel/` and `src/kernel/rwlock/`.

3. **Git hygiene.** Added `.gitignore` for build outputs. Verified `origin` points to `XV6-OS-project`, committed the reorganization, and pushed. Deleted the redundant `os-project` repository from GitHub.

4. **Demo preparation.** Documented the exact screen-recording procedure: build with `make clean && make qemu-nox`, then demonstrate `ps`, `prioritytest`, `rwtest`, `rwwritetest`, and `rwonlywritetest` inside the xv6 shell, exiting QEMU with `Ctrl+A` then `X`.

### Result (Outcome)

- A clean, professional GitHub repository layout with clearly separated docs, patches, kernel sources, and user programs.
- Full Git history preserved across all relocations.
- The project builds and runs correctly under QEMU after the reorganization.
- `XV6-OS-project` is the single canonical repository; `os-project` has been removed.
- `.gitignore` keeps build artifacts out of version control.
- Ready to record a screen demonstration of all kernel features for course submission.

---

## How to Record the Demo (Visual Proof)

1. Install WSL Ubuntu 24.04 and build tools:
   ```bash
   sudo apt update && sudo apt install -y build-essential gcc-multilib qemu-system-x86 git
   ```
2. Clone and build:
   ```bash
   cd ~/cse323-xv6-project
   make clean && make qemu-nox
   ```
3. Inside the xv6 shell, run in order:
   - `ps` — live process table
   - `prioritytest` — aging, CPU decay, `[METRICS]` output
   - `rwtest` — concurrent readers
   - `rwwritetest` — writer priority
   - `rwonlywritetest` — writer mutual exclusion
4. Exit QEMU: `Ctrl+A` then `X`.
5. Record with OBS Studio or Xbox Game Bar (`Win + Alt + R`) and upload the MP4 to GitHub or attach it to your submission.
