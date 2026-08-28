# MiniKernel 🖥️⚙️

A modular, extensible **C++17 Operating System Kernel Simulator** with an interactive CLI shell. MiniKernel models authentic operating system internals — process lifecycle state machines, hardware timer interrupts, preemption, context switching, CPU scheduling policies, and metric analytics — through a clean, decoupled architecture.

[![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-blue.svg?style=for-the-badge&logo=cplusplus)](https://isocpp.org/)
[![Build System](https://img.shields.io/badge/CMake-3.10%2B-brightgreen.svg?style=for-the-badge&logo=cmake)](https://cmake.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg?style=for-the-badge)](https://github.com/AAYUSHBAMBAL/MINIKERNAL)
[![Version](https://img.shields.io/badge/Version-1.0%20(V1%20Complete)-success.svg?style=for-the-badge)]()
[![License](https://img.shields.io/badge/License-MIT-orange.svg?style=for-the-badge)](LICENSE)

---

## 🏛️ V1 System Architecture

```text
                               MINIKERNAL V1
                                     │
                                     ▼
                                  KERNEL
                   (Central Coordinator & State Manager)
                                     │
             ┌───────────────────────┼───────────────────────┐
             ▼                       ▼                       ▼
      PROCESS MANAGER            SCHEDULER                 TIMER
     - Process Table         - Ready Queue           - Simulated Clock
     - PCB Creation          - FCFS, SJF, SRTF       - Interrupt Generator
     - State Transitions     - Round Robin, Priority - Quantum Ticks
     - Parent/Child Links    - Context Switches
             │                       │                       │
             └───────────────────────┼───────────────────────┘
                                     │
                                     ▼
                            INTERACTIVE SHELL
                    - Dual-Mode CLI (Inline / Guided)
                    - Lifecycle & I/O Simulation (block / unblock)
                    - Timer & Step Simulation (tick / timer / sim / step)
                    - Side-by-Side Benchmark (`compare`)
                    - ASCII Gantt Chart & Timing Metrics
```

---

## ✨ Features Implemented in Version 1

### 1. 🔄 Complete Process Management & PCB
- **Process Control Block (PCB)**: Tracks PID, Parent PID, Arrival Time, Burst Time, Remaining Time, Priority, and State.
- **State Machine**: Supports authentic OS state transitions:
  $$\text{NEW} \longrightarrow \text{READY} \rightleftharpoons \text{RUNNING} \longrightarrow \text{WAITING} \longrightarrow \text{TERMINATED}$$
- **Process Table**: Fast $O(1)$ lookup, removal, duplicate PID protection, and sorted hierarchy listing.
- **Process Manager**: Handles process creation (auto-assigned or explicit PID), termination, parent-child relationship tracking, and simulated I/O blocking (`blockProcess` / `unblockProcess`).

### 2. ⏱️ Simulated Hardware Timer & Interrupts
- Models a hardware clock generator that advances simulated time ticks.
- Generates periodic timer interrupts based on a configurable interval or Round Robin quantum.
- Integrates directly with the Kernel to trigger preemption and CPU state re-evaluations.

### 3. ⚡ Five CPU Scheduling Algorithms
MiniKernel includes full implementations of all five classical CPU scheduling policies:

1. **FCFS (First-Come, First-Served)**: Non-preemptive, arrival-order dispatching.
2. **SJF (Shortest Job First)**: Non-preemptive, selects job with smallest initial burst.
3. **SRTF (Shortest Remaining Time First)**: Preemptive, continuously re-evaluates remaining burst time on every clock tick.
4. **Round Robin (RR)**: Preemptive time-slicing with configurable Time Quantum $q$.
5. **Priority Scheduling**: Non-preemptive priority dispatch (lower numerical value = higher precedence).

### 4. 🔀 Context Switching & Preemption Simulation
- Tracks every context switch timestamp, `fromPid`, `toPid`, and preemption event.
- Accurately captures preemption in SRTF and time-slice rotations in Round Robin.
- Detailed visual timeline accessible via `switches` / `cs`.

### 5. 🔁 Unified Kernel Simulation Loop
- **Dual Execution Modes**:
  - **Batch Execution**: Run any algorithm instantly (`fcfs`, `sjf`, `srtf`, `rr`, `priority`).
  - **Single-Tick Step Execution**: Step through CPU ticks one-by-one (`sim`, `step [n]`), observing real-time hardware timer interrupts and running process state.

### 6. 📊 Real-Time Visualizations & Metrics
- **Visual ASCII CPU Gantt Chart**: Automatically groups continuous execution slices and marks CPU `IDLE` periods.
- **Timing Analytics**: Automatic calculation of:
  $$\text{Turnaround Time (TAT)} = \text{End Time} - \text{Arrival Time}$$
  $$\text{Waiting Time (WT)} = \text{Turnaround Time} - \text{Burst Time}$$
  $$\text{Response Time (RT)} = \text{First Start Time} - \text{Arrival Time}$$
- **Comparison Suite (`compare`)**: Runs all 5 algorithms side-by-side on identical workloads and prints a benchmark comparison table.

---

## 💻 Interactive Command Reference

| Category | Command | Description |
|---|---|---|
| **Process Management** | `create [pid] [arr] [burst] [pri] [parent]` | Create a process (supports inline args or interactive prompt) |
| | `list` / `ps` | Display the entire Process Table, PCB states, and child processes |
| | `terminate <pid>` / `kill <pid>` | Mark a process state as `TERMINATED` |
| | `block <pid>` | Simulate I/O request ($\text{RUNNING}/\text{READY} \rightarrow \text{WAITING}$) |
| | `unblock <pid>` | Simulate I/O completion ($\text{WAITING} \rightarrow \text{READY}$) |
| | `remove <pid>` / `rm <pid>` | Remove a process from the Process Table |
| **Simulation & Clock** | `tick [count]` | Advance simulated CPU clock ticks |
| | `timer [interval]` | Inspect or set timer interrupt interval |
| | `sim <algo> [quantum]` | Run unified Kernel simulation loop with real-time interrupt logs |
| | `step [count]` | Step CPU simulation interactively by $N$ clock ticks |
| **CPU Scheduling** | `fcfs` | Run First-Come, First-Served scheduling |
| | `sjf` | Run Shortest Job First scheduling |
| | `srtf` | Run Shortest Remaining Time First (preemptive) scheduling |
| | `rr [quantum]` | Run Round Robin scheduling (default $q=2$) |
| | `priority` | Run Priority scheduling |
| | `compare` | Run and benchmark all 5 algorithms side-by-side |
| **Inspection** | `result` / `metrics` | Display waiting, turnaround, and response time metrics |
| | `gantt` | Display visual CPU Gantt chart |
| | `switches` / `cs` | Display chronological context switch timeline |
| **Utilities** | `reset` | Clear all processes, scheduler state, and timers |
| | `clear` / `cls` | Clear the console screen |
| | `help` | Show command reference menu |
| | `exit` / `quit` | Gracefully shut down MiniKernel |

---

## 🛠️ Build & Run Instructions

### Prerequisites
- **C++ Compiler**: GCC (MinGW for Windows) 7.0+, Clang 5.0+, or MSVC 2017+
- **Build System**: CMake 3.10+

### Build from Source

```bash
# Clone the repository
git clone https://github.com/AAYUSHBAMBAL/MINIKERNAL.git
cd MINIKERNAL

# Configure CMake
cmake -B build -G "MinGW Makefiles"

# Build the executable
cmake --build build

# Run MiniKernel
./build/MiniKERNAL.exe     # Windows
./build/MiniKERNAL         # Linux / macOS
```

---

## 📸 Sample Visualizations

### Process Table Listing (`list` / `ps`):
```text
========================================================================================
                                  PROCESS TABLE                                         
========================================================================================
PID   Parent    Arrival   Burst   Remaining  Priority  State        Children
----------------------------------------------------------------------------------------
1     None      0         5       5          1         NEW          2,3
2     1         1         3       3          2         READY        4
3     1         2         8       8          1         NEW          -
4     2         3         6       6          3         TERMINATED   -
========================================================================================
Total Processes: 4
```

### CPU Gantt Chart (`gantt`):
```text
================================================================================
                              CPU GANTT CHART                                   
================================================================================
+----------+----------+----------+----------+----------+
|    P1    |    P2    |    P1    |    P4    |    P3    |
+----------+----------+----------+----------+----------+
0          1          4          8          14         22         
================================================================================
```

### Context Switch Timeline (`switches` / `cs`):
```text
================================================================================
               CONTEXT SWITCH TIMELINE (SRTF)
================================================================================
Step    Time (tick) From Process  To Process    Action
--------------------------------------------------------------------------------
1       1           P1            P2            Context Switch / Preempt
2       4           P2            P1            Context Switch / Preempt
3       8           P1            P4            Context Switch / Preempt
4       14          P4            P3            Context Switch / Preempt
================================================================================
Total Context Switches: 4
```

### Multi-Algorithm Benchmark Comparison (`compare`):
```text
===================================================================================================
                                    SCHEDULER COMPARISON SUITE                                     
===================================================================================================
Algorithm       Total Time   Ctx Switches   Avg Waiting     Avg Turnaround    Avg Response
---------------------------------------------------------------------------------------------------
FCFS            22           3              5.75            11.25             5.75
SJF             22           3              5.25            10.75             5.25
SRTF            22           4              5.00            10.50             4.25
RR (q=2)        22           11             9.75            15.25             2.00
Priority        22           3              7.00            12.50             7.00
===================================================================================================
```

---

## 🗺️ Master Roadmap

```text
┌──────────────────────────────────────────────────────────────┐
│  ✅ V1: PROCESS MANAGEMENT + CPU SCHEDULING (COMPLETE)       │
│     - Process PCB, Process Table & Process Manager           │
│     - Five CPU Schedulers (FCFS, SJF, SRTF, RR, Priority)    │
│     - Hardware Timer Simulation & Clock Interrupts           │
│     - Preemption, Context Switching & CPU Idle Detection     │
│     - Unified Kernel Simulation Loop & Step Execution        │
│     - Dual-Mode Interactive Shell & Side-by-Side Comparison  │
└──────────────────────────────┬───────────────────────────────┘
                               │
                               ▼
┌──────────────────────────────────────────────────────────────┐
│  🔵 V2: PHYSICAL MEMORY + VIRTUAL FILE SYSTEM (VFS) (NEXT)   │
│     - MemoryManager (First Fit, Best Fit, Worst Fit)         │
│     - Dynamic Coalescing & Fragmentation Tracking            │
│     - Hierarchical Directory Tree & File Operations          │
└──────────────────────────────┬───────────────────────────────┘
                               │
                               ▼
┌──────────────────────────────────────────────────────────────┐
│  🟣 V3: VIRTUAL MEMORY + DEADLOCK DETECTION                  │
│     - Page Table, Address Translation, FIFO & O(1) LRU       │
│     - Resource Manager, Wait-For Graph & Banker's Algorithm  │
└──────────────────────────────┬───────────────────────────────┘
                               │
                               ▼
┌──────────────────────────────────────────────────────────────┐
│  🟠 V4: CONCURRENCY, PERSISTENCE & SYSTEM POLISH             │
│     - Multi-threading, Mutexes, Producer-Consumer, IPC       │
│     - SQLite Database State Persistence (Save/Load)          │
└──────────────────────────────────────────────────────────────┘
```

---

## 📄 License
This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
