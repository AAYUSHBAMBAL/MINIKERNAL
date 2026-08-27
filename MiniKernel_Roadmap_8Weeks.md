# 🧠 OFFICIAL MiniKERNAL MASTER ROADMAP

This document contains the single, frozen, master development roadmap for **MiniKERNAL**. All development follows this exact sequence. Every new subsystem naturally builds on and depends on concepts learned in earlier stages.

```text
                         MINIKERNAL
                             │
                             ↓
                    ┌─────────────────┐
                    │ V1 PROCESS + CPU│
                    └────────┬────────┘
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
                    │ IPC + SYSCALLS  │
                    │ + INTEGRATION   │
                    └────────┬────────┘
                             ↓
                       FINAL KERNEL
```

---

## 📌 Development Philosophy & Core Rule

1. **Incremental Subsystem Building**: We do not jump ahead. We finish the current stage, test it, understand it, and only then move to the next stage.
2. **Pedagogical Progression**: The goal is not merely adding features, but building a deep, coherent understanding of OS internals, Data Structures & Algorithms (DSA), and Object-Oriented Design (OOP).
3. **Core CS Showcased**:
   - **V1 (CPU & Processes)**: Polymorphism, Queues, Priority Queues, Context Switching.
   - **V2 (RAM & VFS)**: Vectors, Memory Allocation Theory, N-ary Trees, HashMaps, Recursion.
   - **V3 (Virtual Memory & Deadlock)**: Doubly Linked Lists + HashMaps ($O(1)$ LRU), Graphs, DFS Cycle Detection, Banker's Algorithm.
   - **V4 (Concurrency & Syscalls)**: Real POSIX/C++ Threads, Mutexes, Condition Variables, IPC Message Queues, System Calls, Relational Persistence (SQLite).

---

## 🟢 V1 — PROCESS MANAGEMENT + CPU SCHEDULING

**Goal**: Understand process lifecycles, PCBs, scheduling policies, preemption, context switching, and I/O blocking.

- [x] **V1.1 — Project Architecture**
  - Establish `src/process/`, `src/scheduler/`, `src/shell/`, `src/gantt/`, `src/kernal/`.
  - CMake build pipeline configuration.
- [x] **V1.2 — Process / PCB Class**
  - Attributes: PID, Arrival, Burst, Remaining, Priority, State, Start, End, Waiting, Turnaround, Response times.
  - States: `NEW`, `READY`, `RUNNING`, `WAITING`, `TERMINATED`.
- [x] **V1.3 — Ready Queue Subsystem**
  - Custom wrapper around `std::queue<process>` for FIFO queue management.
- [x] **V1.4 — Scheduler Interface (Polymorphism)**
  - Abstract base class `Scheduler` with pure virtual `schedule()` method.
- [x] **V1.5 — FCFS (First-Come, First-Served)**
  - Non-preemptive scheduling by arrival time.
- [x] **V1.6 — SJF (Shortest Job First)**
  - Non-preemptive scheduling by initial burst time.
- [x] **V1.7 — SRTF (Shortest Remaining Time First)**
  - Preemptive scheduling by shortest remaining burst time at each clock tick.
- [x] **V1.8 — Round Robin (RR)**
  - Preemptive time-sliced scheduling with configurable Time Quantum.
- [x] **V1.9 — Priority Scheduling**
  - Non-preemptive scheduling driven by process priority.
- [ ] **V1.10 — CPU Context Switching ⭐**
  - Track `from_pid`, `to_pid`, switch timestamp, and context-switch overhead cost.
- [ ] **V1.11 — Process Blocking / I/O Simulation**
  - Activate `WAITING` state: `RUNNING` ➔ `I/O request` ➔ `WAITING` ➔ `I/O complete` ➔ `READY`.
- [ ] **V1.12 — Timer / Interrupt Simulation**
  - Model clock ticks and hardware timer interrupts driving scheduler preemption (`Timer -> Interrupt -> Scheduler -> Context Switch`).
- [ ] **V1.13 — Scheduler Comparison Suite (`compare`)**
  - Benchmark command executing all 5 algorithms on the identical process set and displaying side-by-side metric tables.

**🎯 V1 Checkpoint**: Be able to explain the entire lifecycle of a process from creation to termination without referencing code.

---

## 🔵 V2 — PHYSICAL MEMORY + FILESYSTEM (VFS)

**Goal**: Transition from CPU scheduling to RAM allocation management and hierarchical directory tree handling.

- [ ] **V2.1 — Physical Memory Model**
  - Create `MemoryManager` and `MemoryBlock` simulating RAM (e.g. 1024 units).
- [ ] **V2.2 — Dynamic Memory Allocation**
  - Implement **First Fit**, **Best Fit**, and **Worst Fit** allocation strategies.
- [ ] **V2.3 — Memory Deallocation (`free`)**
  - Free memory when processes terminate or execute manual release.
- [ ] **V2.4 — Memory Coalescing & Fragmentation**
  - Automatically merge adjacent free memory blocks; track internal/external fragmentation.
- [ ] **V2.5 — Memory Visualization (`mem status`)**
  - Render visual memory block maps: `| P1 | FREE | P2 | FREE |` with usage statistics.
- [ ] **V2.6 — Process + Memory Integration**
  - Allocate memory when process is created; release RAM automatically on process termination.
- [ ] **V2.7 — Virtual File System (VFS) Fundamentals**
  - Create `VFSNode` base class for files and directories.
- [ ] **V2.8 — Directory Tree Architecture**
  - Represent file hierarchy using N-ary Tree and `std::unordered_map` for $O(1)$ child lookups.
- [ ] **V2.9 — File & Directory Manipulation Commands**
  - Commands: `mkdir`, `touch`, `ls`, `cd`, `pwd`.
- [ ] **V2.10 — File Operations & Tree Inspection**
  - Commands: `write`, `cat`, `rm`, `rmdir`, `tree`.
- [ ] **V2.11 — Path Resolution**
  - Support absolute paths (`/home/user/file.txt`), relative paths, `.`, and `..` (recursion).
- [ ] **V2.12 — Filesystem Validation & Error Handling**
  - Enforce duplicate name prevention, invalid path checks, non-empty directory protection.

**🎯 V2 Checkpoint**: Be able to explain how MiniKERNAL allocates RAM blocks and resolves nested filesystem paths.

---

## 🟡 V3 — VIRTUAL MEMORY + DEADLOCK MANAGEMENT

**Goal**: Model paging, page faults, hardware address translation, $O(1)$ LRU caching, and Resource Allocation Graph deadlock detection.

- [ ] **V3.1 — Pages and Frames**
  - Map logical Virtual Pages to physical Memory Frames.
- [ ] **V3.2 — Page Table**
  - Build `PageTable` mapping virtual page numbers to frame indices with valid/invalid bits.
- [ ] **V3.3 — Address Translation**
  - Translate `Virtual Address` ➔ `Page Number` + `Offset` ➔ `Physical Frame` + `Offset`.
- [ ] **V3.4 — Page Fault Handler**
  - Trigger page fault on invalid page access; invoke page replacement policy.
- [ ] **V3.5 — FIFO Page Replacement**
  - Queue-based page eviction tracking page hits, faults, and hit ratios.
- [ ] **V3.6 — $O(1)$ LRU Page Replacement ⭐⭐⭐⭐⭐**
  - Implement Least Recently Used (LRU) using **HashMap + Doubly Linked List** for $O(1)$ operations (`lookup`, `insert`, `evict`).
- [ ] **V3.7 — Page Replacement Comparison (`compare-pages`)**
  - Compare FIFO vs LRU fault counts on identical reference strings.
- [ ] **V3.8 — Resource Manager**
  - Model processes requesting, holding, and releasing simulated system resources.
- [ ] **V3.9 — Resource Allocation Graph (RAG)**
  - Represent Process-Resource dependencies as a Directed Graph (Adjacency List).
- [ ] **V3.10 — Deadlock Detection (`check-deadlock`)**
  - Run Depth-First Search (DFS) cycle detection to identify deadlocked process chains.
- [ ] **V3.11 — Deadlock Avoidance (Banker's Algorithm) ⭐**
  - Evaluate Safe vs Unsafe states using Available, Allocation, Need, and Max matrices.

**🎯 V3 Checkpoint**: Be able to explain what occurs during a page fault and how DFS identifies resource deadlocks.

---

## 🔴 V4 — CONCURRENCY + IPC + SYSTEM CALLS + FINAL KERNEL

**Goal**: Introduce real C++ multi-threading, IPC, system-call kernel abstraction layer, and SQLite session persistence.

- [ ] **V4.1 — Multi-Threading**
  - Spawn concurrent worker threads using `std::thread`.
- [ ] **V4.2 — Race Condition Demonstration**
  - Demonstrate unsynchronized access to shared counters leading to data races.
- [ ] **V4.3 — Mutex Synchronization**
  - Protect critical sections using `std::mutex` and `std::lock_guard`.
- [ ] **V4.4 — Condition Variables (Producer-Consumer)**
  - Implement thread communication using `std::condition_variable` (`wait`, `notify`).
- [ ] **V4.5 — Inter-Process Communication (IPC)**
  - Build an `IPCManager` supporting simulated Message Queues and Pipes.
- [ ] **V4.6 — System Calls Abstraction Layer ⭐⭐⭐⭐⭐**
  - Decouple Shell from subsystems using formal kernel system calls (`sys_create_process`, `sys_allocate_memory`, `sys_read`, `sys_write`).
- [ ] **V4.7 — Final Centralized Kernel Coordinator**
  - Refactor `Kernel` as the single coordinator delegating to decoupled managers.
- [ ] **V4.8 — Subsystem Separation of Concerns**
  - Enforce clean separation across ProcessManager, Scheduler, MemoryManager, VFS, and IPC.
- [ ] **V4.9 — Relational Database Persistence (SQLite)**
  - Store system state in SQLite database (`processes`, `filesystem_nodes`, `memory_blocks`, `resources`).
- [ ] **V4.10 — Session Management (`save` / `load`)**
  - Persist and restore entire kernel sessions across execution restarts.
- [ ] **V4.11 — Automated Unit Test Suite**
  - Test edge cases across Scheduler, Memory, VFS, LRU, and Deadlock modules using GoogleTest or Catch2.
- [ ] **V4.12 — Documentation & Architecture Portfolio**
  - Finalize comprehensive architecture diagrams, design decisions, performance benchmarks, and portfolio documentation.

---

## 🏆 Final System Architecture Overview

```text
                         ┌──────────────┐
                         │    SHELL     │
                         └──────┬───────┘
                                │
                         SYSTEM CALLS
                                │
                         ┌──────▼───────┐
                         │    KERNEL    │
                         └──────┬───────┘
                                │
       ┌────────────┬───────────┼────────────┬────────────┐
       │            │           │            │            │
       ▼            ▼           ▼            ▼            ▼
   PROCESS      SCHEDULER    MEMORY         VFS          IPC
   MANAGER                     │
       │                       │
       │                 ┌─────┴─────┐
       │                 │           │
       │                 ▼           ▼
       │             Physical      Virtual
       │              Memory       Memory
       │                            │
       │                       FIFO / LRU
       │
       ├── Threads
       └── States

                       RESOURCE MANAGER
                              │
                              ↓
                         DEADLOCK
```
