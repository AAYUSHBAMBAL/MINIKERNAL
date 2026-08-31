# MiniKernel 🖥️⚙️

A modular, extensible **C++17 Operating System Kernel Simulator** with an interactive CLI shell. MiniKernel authentically models core operating system internals — process lifecycle state machines, hardware timer interrupts, preemption, context switching, CPU scheduling policies, physical memory allocation with dynamic coalescing, and a hierarchical Virtual File System (VFS).

[![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-blue.svg?style=for-the-badge&logo=cplusplus)](https://isocpp.org/)
[![Build System](https://img.shields.io/badge/CMake-3.10%2B-brightgreen.svg?style=for-the-badge&logo=cmake)](https://cmake.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg?style=for-the-badge)](https://github.com/AAYUSHBAMBAL/MINIKERNAL)
[![Version](https://img.shields.io/badge/Version-2.0%20(V2%20Complete)-success.svg?style=for-the-badge)]()
[![License](https://img.shields.io/badge/License-MIT-orange.svg?style=for-the-badge)](LICENSE)

---

## 🏛️ System Architecture (V2)

```text
                                  MINIKERNAL V2
                                        │
                                        ▼
                                     KERNEL
                      (Central Coordinator & State Manager)
                                        │
        ┌───────────────────┬───────────┴───────────┬───────────────────┐
        ▼                   ▼                       ▼                   ▼
 PROCESS MANAGER        SCHEDULER                 TIMER          PHYSICAL MEMORY
 - Process Table     - Ready Queue           - Hardware Clock    - Memory Blocks
 - PCB Creation      - FCFS, SJF, SRTF       - Timer Interrupts  - First / Best / Worst
 - State Transitions - Round Robin, Priority - Quantum Ticks     - Splitting & Coalesce
 - Parent/Child Links- Context Switches                          - External Frag Stats
        │                   │                       │                   │
        └───────────────────┼───────────────────────┼───────────────────┘
                            │                       │
                            ▼                       ▼
                   VIRTUAL FILESYSTEM (VFS)   INTERACTIVE SHELL
                   - Directory Tree (/, /..)  - Dynamic Path Prompt (MiniKERNAL:/dir>>)
                   - Files & Content I/O      - Interactive / Inline Modes
                   - Path Resolution (., ..)  - Integrated Process, Memory & VFS CLI
                   - Recursive ASCII Tree     - Real-Time Visualizations & Metrics
```

---

## ✨ Features Implemented (V1 & V2)

### 🟢 Version 1 — Process Management & CPU Scheduling

#### 1. Complete Process Management & PCB
- **Process Control Block (PCB)**: Tracks PID, Parent PID, Arrival Time, Burst Time, Remaining Time, Priority, State, and Memory Size.
- **State Machine**: Supports authentic OS state transitions:
  $$\text{NEW} \longrightarrow \text{READY} \rightleftharpoons \text{RUNNING} \longrightarrow \text{WAITING} \longrightarrow \text{TERMINATED}$$
- **Process Table**: Fast lookup, removal, duplicate PID protection, and sorted hierarchy listing.
- **Process Manager**: Handles process creation (auto-assigned or explicit PID), termination, parent-child relationship tracking, and simulated I/O blocking (`blockProcess` / `unblockProcess`).

#### 2. Simulated Hardware Timer & Interrupts
- Hardware clock simulation advancing time ticks.
- Generates periodic timer interrupts based on a configurable interval or Round Robin quantum.
- Integrates directly with the Kernel to drive preemption and CPU state evaluation.

#### 3. Five CPU Scheduling Policies
1. **FCFS (First-Come, First-Served)**: Non-preemptive, arrival-order dispatching.
2. **SJF (Shortest Job First)**: Non-preemptive, shortest burst first.
3. **SRTF (Shortest Remaining Time First)**: Preemptive, dynamic remaining burst re-evaluation.
4. **Round Robin (RR)**: Preemptive time-slicing with configurable Time Quantum $q$.
5. **Priority Scheduling**: Non-preemptive priority dispatch (lower numerical value = higher precedence).

#### 4. Context Switching, Preemption & Visualizations
- Detailed chronological context switch tracking (`fromPid`, `toPid`, timestamps).
- **ASCII Gantt Chart**: Automatic grouping of execution slices and `IDLE` periods.
- **Comparison Suite (`compare`)**: Side-by-side benchmark comparison of all 5 algorithms on identical workloads.

---

### 🔵 Version 2 — Physical Memory Management & Virtual File System (VFS)

#### 1. Physical Memory Management (`MemoryManager` & `MemoryBlock`)
- **Configurable RAM Pool**: Dynamic pool initialization with custom memory capacities.
- **Three Dynamic Allocation Strategies**:
  - **First Fit**: Allocates the first available free hole with $\text{size} \ge \text{requested}$.
  - **Best Fit**: Allocates the hole that minimizes leftover slack ($\min(\text{hole size} - \text{requested})$).
  - **Worst Fit**: Allocates the largest available hole to leave large usable remainders.
- **Dynamic Block Splitting**: Automatically divides holes into an allocated block and a remainder free block.
- **Automatic 3-Way Coalescing**:
  - Left neighbor merge, right neighbor merge, and full 3-way adjacent free block merging on deallocation.
- **Fragmentation Metrics & ASCII Visualization**:
  - Real-time calculation of used memory, free memory, largest contiguous block, and external fragmentation warnings.

#### 2. Hierarchical Virtual File System (VFS)
- **Object-Oriented Node Structure**: `VFSNode` base class with derived `Directory` and `File` implementations.
- **Path Resolution Engine**:
  - Supports absolute paths (`/home/docs/file.txt`), relative paths (`docs/file.txt`), parent traversal (`..`), and current directory (`.`).
- **File CRUD & Content I/O**:
  - `touch` / `create_file`: Create files.
  - `write`: Overwrite content.
  - `append`: Append content with dynamic byte size tracking.
  - `cat` / `read`: Read and print file contents.
  - `rm`: Remove files or empty directories.
  - `rmdir`: Remove empty directories (protected against non-empty deletions).
- **Hierarchical Recursive Tree (`tree`)**: Beautiful ASCII tree rendering with branches (`├── `, `└── `).
- **Dynamic Shell Prompt**: Real-time prompt reflecting current VFS path (`MiniKERNAL:/docs>> `).

---

## 💻 Interactive Command Reference

### Process Management
| Command | Description |
|---|---|
| `create [pid] [arr] [burst] [pri] [parent] [mem]` | Create a process (interactive prompt if arguments omitted) |
| `list` / `ps` | Display Process Table, PCB states, and child processes |
| `terminate <pid>` / `kill <pid>` | Transition process state to `TERMINATED` (frees assigned memory) |
| `block <pid>` | Simulate I/O request ($\text{RUNNING}/\text{READY} \rightarrow \text{WAITING}$) |
| `unblock <pid>` | Simulate I/O completion ($\text{WAITING} \rightarrow \text{READY}$) |
| `remove <pid>` | Remove a process from the Process Table |

### Physical Memory Management (V2)
| Command | Description | Example |
|---|---|---|
| `mem` / `mem status` | Display physical memory blocks table and fragmentation stats | `mem status` |
| `mem alloc <pid> <size> [first\|best\|worst]` | Allocate RAM to a process using chosen strategy | `mem alloc 1 30 best` |
| `mem free <pid>` | Free process RAM and trigger automatic 3-way coalescing | `mem free 1` |
| `mem reset [size]` | Re-initialize physical RAM pool (default 100 units) | `mem reset 256` |
| `mem test` / `mem demo` | Run interactive memory simulation and strategy verification | `mem test` |

### Virtual Filesystem (VFS) (V2)
| Command | Description | Example |
|---|---|---|
| `pwd` | Print current working directory path | `pwd` |
| `mkdir [dirname]` | Create a directory | `mkdir docs` |
| `touch [filename]` / `mkfile` | Create an empty file | `touch notes.txt` |
| `ls [path]` / `dir` | List directory contents with types (`[DIR]`, `[FILE]`) and sizes | `ls /` |
| `cd [path]` | Change working directory (supports `..`, `/`, nested paths) | `cd docs` |
| `cat [filepath]` / `read` | Read and display file contents | `cat readme.txt` |
| `write [filepath] [text...]` | Overwrite content in a file | `write notes.txt Kernel notes` |
| `append [filepath] [text...]` | Append content to a file | `append notes.txt More data` |
| `rm [name]` | Remove a file or empty directory | `rm notes.txt` |
| `rmdir [dirname]` | Remove an empty directory | `rmdir docs` |
| `tree` | Display full recursive hierarchical filesystem tree | `tree` |

### CPU Scheduling & Simulation
| Command | Description |
|---|---|
| `fcfs` | Run First-Come, First-Served scheduling |
| `sjf` | Run Shortest Job First scheduling |
| `srtf` | Run Shortest Remaining Time First (preemptive) scheduling |
| `rr [quantum]` | Run Round Robin scheduling (default $q=2$) |
| `priority` | Run Priority scheduling |
| `compare` | Run and benchmark all 5 algorithms side-by-side |
| `sim <algo> [quantum]` | Run unified Kernel simulation loop with real-time interrupt logs |
| `step [count]` | Step CPU simulation interactively by $N$ clock ticks |
| `tick [count]` | Advance simulated clock by $N$ ticks |
| `timer [interval]` | Inspect or configure hardware timer interrupt interval |
| `result` / `metrics` | Display waiting, turnaround, and response metrics |
| `gantt` | Display visual CPU Gantt chart |
| `switches` / `cs` | Display chronological context switch timeline |

### Utilities
| Command | Description |
|---|---|
| `reset` | Clear all processes, scheduler state, memory, and filesystem |
| `clear` / `cls` | Clear the terminal screen |
| `help` | Display command reference manual |
| `exit` / `quit` | Gracefully shut down MiniKernel |

---

## 🛠️ Build & Run Instructions

### Prerequisites
- **C++ Compiler**: GCC (MinGW for Windows) 7.0+, Clang 5.0+, or MSVC 2017+ (with C++17 support)
- **Build System**: CMake 3.10+

### Build All Targets
```bash
# Configure CMake
cmake -B build

# Compile MiniKernel and test suites
cmake --build build

# Run the interactive MiniKernel shell
./build/MiniKERNAL.exe     # Windows
./build/MiniKERNAL         # Linux / macOS
```

### Running Unit Tests
```bash
# Run Physical Memory Unit Tests
./build/test_memory.exe

# Run Virtual Filesystem Unit Tests
./build/test_vfs.exe
```

---

## 📸 Sample Visualizations

### 1. Physical Memory Status (`mem status`):
```text
======================================================================
                        PHYSICAL MEMORY STATUS                        
======================================================================
Total Memory : 100 units | Used: 45 units | Free: 55 units
Total Blocks : 4 | Largest Free Contiguous Block: 35 units
----------------------------------------------------------------------
Block # Address Range     Size        Status      Owner
----------------------------------------------------------------------
0       [0 - 25)          25 units    ALLOCATED   PID 1
1       [25 - 60)         35 units    FREE        -
2       [60 - 80)         20 units    ALLOCATED   PID 3
3       [80 - 100)        20 units    FREE        -
======================================================================
```

### 2. Hierarchical Filesystem Tree (`tree`):
```text
====================================================
             VIRTUAL FILESYSTEM TREE                
====================================================
/
├── docs/
│   ├── readme.txt (44 B)
│   └── notes.txt (20 B)
├── bin/
│   └── app.bin (128 B)
└── projects/
    └── main.cpp (24 B)
```

### 3. CPU Gantt Chart (`gantt`):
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

### 4. Scheduler Comparison Suite (`compare`):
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
│  ✅ V2: PHYSICAL MEMORY + VIRTUAL FILE SYSTEM (VFS) (COMPLETE)│
│     - MemoryManager (First Fit, Best Fit, Worst Fit)         │
│     - Dynamic Block Splitting & 3-Way Coalescing             │
│     - External Fragmentation Tracking & Memory Table Map     │
│     - Hierarchical Directory Tree (VFSNode, Directory, File) │
│     - Path Resolution (., .., /, absolute, relative)         │
│     - File CRUD, Content Write/Append/Read & ASCII Tree      │
│     - Dynamic Working Directory Shell Prompt                 │
│     - Automated Unit Tests (test_memory, test_vfs)           │
└──────────────────────────────┬───────────────────────────────┘
                               │
                               ▼
┌──────────────────────────────────────────────────────────────┐
│  🟣 V3: VIRTUAL MEMORY + DEADLOCK DETECTION (UPCOMING)       │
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
