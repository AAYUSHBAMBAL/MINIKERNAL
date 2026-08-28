# 🧠 OFFICIAL MiniKERNAL MASTER ROADMAP (v2, Architecture-Fixed)

> **This document is frozen. All development follows this exact sequence.**
> Tiering: `[MUST]` = non-negotiable. `[STRONG]` = do after MUST is solid. `[STRETCH]` = cut without guilt if time runs short.

```text
                         MINIKERNAL
                             │
                             ↓
                    ┌─────────────────────┐
                    │  V1 PROCESS + CPU   │
                    │ + CORE ARCHITECTURE │
                    └────────┬────────────┘
                             ↓
                    ┌─────────────────┐
                    │ V2 PHYSICAL RAM │
                    │    + VFS        │
                    └────────┬────────┘
                             ↓
                    ┌─────────────────┐
                    │ V3 VIRTUAL      │
                    │    MEMORY       │
                    │    + DEADLOCK   │
                    └────────┬────────┘
                             ↓
                    ┌─────────────────┐
                    │ V4 CONCURRENCY  │
                    │ IPC + PERSIST   │
                    │ + POLISH        │
                    └────────┬────────┘
                             ↓
                       FINAL KERNEL
```

Key changes from previous roadmap:
- Syscall interface defined in **V1** (not bolted on in V4) — every subsystem routes through it from day one.
- **Kernel log** (dmesg-style) moved to V1 — free debugging output for the rest of the project.
- **Smart pointers**, **dependency injection**, **Factory pattern**, and **command dispatch table** are explicit V1 setup tasks.
- Every feature tagged `[MUST]`, `[STRONG]`, or `[STRETCH]`.

---

## 🟢 V1 — PROCESS MANAGEMENT + CPU SCHEDULING + CORE ARCHITECTURE

**Goal**: Process lifecycle, scheduling policies, and the architectural seams (syscalls, logging, DI, factory) that every later version builds on.

- [x] **V1.1 — Project Architecture & Build** `[MUST]`
  - Folder structure, CMake pipeline.
- [ ] **V1.2 — Kernel Log (dmesg)** `[MUST]`
  - `Kernel::log(event, timestamp)` — every subsystem writes here from the start. Built first because you'll use it to debug everything else.
- [ ] **V1.3 — Syscall Interface** `[MUST]`
  - Kernel exposes `sys_create_process()`, `sys_schedule()` etc. All shell commands route through this — never touching subsystems directly. Future versions add `sys_*` methods here, not new coupling points.
- [ ] **V1.4 — Command Dispatch Table** `[MUST]`
  - `unordered_map<string, function<void(vector<string>&)>>` instead of `if/else` chains. New commands = one line added.
- [x] **V1.5 — Process / PCB Class** `[MUST]`
  - PID, arrival, burst, remaining, priority, state, timestamps. States: `NEW`, `READY`, `RUNNING`, `WAITING`, `TERMINATED`.
  - Owned via `std::unique_ptr<Process>` in the process table — no raw `new`/`delete`.
- [x] **V1.6 — Ready Queue Subsystem** `[MUST]`
  - Wrapper around `std::queue`, constructed via dependency injection (passed into Scheduler, not global).
- [ ] **V1.7 — Scheduler Interface + Factory** `[MUST]`
  - Abstract `Scheduler` base with pure virtual `run()`. `createScheduler(Algorithm)` factory returns `unique_ptr<Scheduler>`.
- [x] **V1.8 — FCFS** `[MUST]`
- [x] **V1.9 — SJF** `[MUST]`
- [x] **V1.10 — SRTF** `[MUST]`
- [x] **V1.11 — Round Robin** `[MUST]`
- [x] **V1.12 — Priority Scheduling** `[MUST]`
- [ ] **V1.13 — ExecutionSlice + GanttPrinter Separation** `[MUST]`
  - `Scheduler::run()` returns `vector<ExecutionSlice>` (data only). A separate `GanttPrinter` turns it into text. No printing inside scheduling logic.
- [ ] **V1.14 — Context Switching** `[STRONG]`
  - Track `from_pid`, `to_pid`, switch cost; feed into total time calculations.
- [ ] **V1.15 — I/O Blocking Simulation** `[STRONG]`
  - `RUNNING` → `WAITING` → `READY` cycle.
- [ ] **V1.16 — Scheduler Comparison Suite (`compare`)** `[MUST]`
  - Run all 5 algorithms on identical input, tabulate results side-by-side.
- [ ] **V1.17 — Unit Tests (Scheduler)** `[MUST]`
  - Write now, not deferred to V4. Verify against known textbook examples.
- [ ] **V1.18 — Timer/Interrupt Simulation** `[STRETCH]`
  - Only worth it if it actually drives preemption in the event loop.

**🎯 V1 Checkpoint**: All 5 algorithms give textbook-correct numbers; kernel log shows a readable trace of a full session; adding a 6th algorithm requires touching only the factory + one new file.

---

## 🔵 V2 — PHYSICAL MEMORY + FILESYSTEM (VFS)

**Goal**: RAM allocation and hierarchical filesystem, both wired through the V1 syscall layer and logger.

- [ ] **V2.1 — Physical Memory Model** `[MUST]`
  - `MemoryManager`, `MemoryBlock`. Config-driven RAM size (not hardcoded).
- [ ] **V2.2 — Allocation Strategies** `[MUST]`
  - First Fit, Best Fit, Worst Fit — via a small strategy interface, not separate hardcoded functions.
- [ ] **V2.3 — Deallocation (`free`)** `[MUST]`
- [ ] **V2.4 — Coalescing & Fragmentation Tracking** `[STRONG]`
  - Merge adjacent free blocks; report internal/external fragmentation stats.
- [ ] **V2.5 — Memory Visualization (`mem status`)** `[MUST]`
- [ ] **V2.6 — Process + Memory Integration via Syscalls** `[MUST]`
  - `sys_allocate_memory()`, `sys_free_memory()` added to the V1 syscall interface.
- [ ] **V2.7 — VFS Base (`VFSNode`, `File`, `Directory`)** `[MUST]`
  - `Directory` owns children as `unordered_map<string, unique_ptr<VFSNode>>`.
- [ ] **V2.8 — Directory Tree + Path Resolution** `[MUST]`
  - `mkdir`, `touch`, `ls`, `cd`, `pwd`; absolute/relative paths, `.`/`..` via recursion.
- [ ] **V2.9 — File Operations** `[MUST]`
  - `write`, `cat`, `rm`, `rmdir`, `tree`.
- [ ] **V2.10 — Filesystem Validation** `[MUST]`
  - Duplicate names, invalid paths, non-empty directory protection.
- [ ] **V2.11 — Unit Tests (Memory + VFS)** `[MUST]`
  - Write alongside features, not deferred.

**🎯 V2 Checkpoint**: Memory allocation correct under all 3 strategies with visible fragmentation demo; nested mkdir/cd/rm never corrupts the tree.

---

## 🟡 V3 — VIRTUAL MEMORY + DEADLOCK MANAGEMENT

**Goal**: Paging, page faults, O(1) LRU, and deadlock detection — the DSA-heaviest version.

- [ ] **V3.1 — Pages & Frames** `[MUST]`
- [ ] **V3.2 — Page Table** `[MUST]`
  - Virtual page → frame index, valid/invalid bits.
- [ ] **V3.3 — Address Translation** `[MUST]`
  - Virtual address → (page, offset) → (frame, offset) → Physical address.
- [ ] **V3.4 — Page Fault Handler** `[MUST]`
- [ ] **V3.5 — FIFO Page Replacement** `[MUST]`
- [ ] **V3.6 — O(1) LRU Page Replacement ⭐⭐⭐⭐⭐** `[MUST]`
  - `unordered_map` + doubly linked list (`std::list`). Budget extra time — hardest DSA piece in the project.
- [ ] **V3.7 — Page Replacement Compare (`compare-pages`)** `[MUST]`
- [ ] **V3.8 — Resource Manager** `[MUST]`
  - Request/hold/release, injected (not global).
- [ ] **V3.9 — Resource Allocation Graph** `[MUST]`
  - Adjacency list representation.
- [ ] **V3.10 — Deadlock Detection (`check-deadlock`)** `[MUST]`
  - DFS cycle detection, report exact cycle path.
- [ ] **V3.11 — Banker's Algorithm** `[STRONG]`
  - Available/Allocation/Need/Max matrices; safety check. Do after detection works.
- [ ] **V3.12 — Unit Tests (Paging + Deadlock)** `[MUST]`
  - Verify FIFO/LRU fault counts against a known reference string; verify detection on constructed deadlock and safe scenarios.

**🎯 V3 Checkpoint**: Page fault counts match a textbook reference string; deadlock detection correctly flags and clears constructed scenarios.

---

## 🔴 V4 — CONCURRENCY + IPC + PERSISTENCE + POLISH

**Goal**: Real threading, IPC tied to real threads, persistence, and the presentation layer that makes everything shine.

- [ ] **V4.1 — Real Threading** `[MUST]`
  - `std::thread`, shared counter demo.
- [ ] **V4.2 — Race Condition Demo** `[MUST]`
  - No lock → visibly wrong count.
- [ ] **V4.3 — Mutex Fix** `[MUST]`
  - `std::mutex` + `std::lock_guard` → correct count. This pairing (broken → fixed) is the strongest single demo moment.
- [ ] **V4.4 — Condition Variables (Producer-Consumer)** `[STRONG]`
- [ ] **V4.5 — IPC (Message Queues)** `[STRONG]`
  - Build wired directly into V4.4's producer-consumer — not a disconnected standalone demo.
- [ ] **V4.6 — Full Subsystem Decoupling Refactor** `[STRETCH]`
  - Since syscalls were built in V1, this is now light cleanup, not a rewrite.
- [ ] **V4.7 — SQLite Persistence** `[MUST]`
  - Schema: `processes`, `filesystem_nodes` (self-referencing for tree), `memory_blocks`, `resources`.
- [ ] **V4.8 — Save / Load** `[MUST]`
- [ ] **V4.9 — Full Test Suite Pass** `[MUST]`
  - Consolidate tests written incrementally since V1 — now fast, not a scramble.
- [ ] **V4.10 — Script / Demo Mode** `[MUST]`
  - `.txt` command file replay — for a reliable, typo-proof demo.
- [ ] **V4.11 — Colored / Formatted Terminal Output** `[MUST]`
  - State colors, deadlock banner — cheap, high visual payoff.
- [ ] **V4.12 — README + Architecture Docs** `[MUST]`
  - Demo GIF, diagram, feature table, benchmark analysis, design decisions, how-to-run.

**🎯 V4 Checkpoint**: Race condition reliably reproducible and fixable on command; save/load round-trips correctly; full demo runs unattended via script mode.

---

## 🧩 DSA Progression (Deliberate, Not Random)

```
V1: Queue, Sorting, Priority Queue
  ↓
V2: Vector, HashMap, N-ary Tree
  ↓
V3: Doubly Linked List + HashMap (O(1) LRU), Graph, DFS
  ↓
V4: Thread-safe structures, Synchronization, SQL relational schemas
```

## 🏛️ OOP Progression

```
V1: Classes, Encapsulation, Inheritance, Polymorphism, Factory Pattern
  ↓
V2: Composition, Ownership (unique_ptr), Tree Objects
  ↓
V3: Abstraction, Algorithm Interfaces
  ↓
V4: Modular Architecture, Dependency Injection, System Abstraction
```

---

## 🏆 Final System Architecture

```text
                         ┌──────────────┐
                         │    SHELL     │
                         └──────┬───────┘
                                │
                     ┌──────────▼──────────┐
                     │  SYSCALL INTERFACE  │
                     └──────────┬──────────┘
                                │
                         ┌──────▼───────┐
                         │    KERNEL    │
                         │  (dispatch   │
                         │   table +    │
                         │   KernelLog) │
                         └──────┬───────┘
                                │
       ┌────────┬───────────────┼──────────┬──────────┐
       │        │               │          │          │
       ▼        ▼               ▼          ▼          ▼
   PROCESS  SCHEDULER        MEMORY       VFS        IPC
   TABLE      │                │
   (unique_   │           ┌────┴────┐
    ptr<P>)   │           │         │
              │           ▼         ▼
              │       Physical   Virtual
              │        Memory    Memory
              │                    │
              │               FIFO / O(1) LRU
              │
         Factory creates:
         FCFS | SJF | SRTF | RR | Priority

                       RESOURCE MANAGER
                              │
                         WAIT-FOR GRAPH
                              │
                    DFS CYCLE DETECTION
                         (DEADLOCK)
```

---

## ⚠️ Concepts We Intentionally Exclude

These would turn MiniKERNAL into a real OS implementation, not a kernel simulator:

- ❌ Actual bootloader or kernel mode
- ❌ Real CPU instruction execution
- ❌ Hardware drivers
- ❌ Real page tables (MMU level)
- ❌ Actual disk driver or network stack
- ❌ ELF loader or compiler
