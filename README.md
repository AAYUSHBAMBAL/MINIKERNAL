# MiniKernel 🖥️⚙️

A modular, lightweight C++17 **Operating System Kernel Simulator** built to demonstrate core OS concepts through an interactive CLI shell, Process Control Block (PCB) state management, custom Ready Queue handling, visual ASCII Gantt Charts, and five fundamental CPU scheduling algorithms.

[![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-blue.svg?style=for-the-badge&logo=cplusplus)](https://isocpp.org/)
[![Build System](https://img.shields.io/badge/CMake-3.10%2B-brightgreen.svg?style=for-the-badge&logo=cmake)](https://cmake.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg?style=for-the-badge)](https://github.com/AAYUSHBAMBAL/MINIKERNAL)
[![License](https://img.shields.io/badge/License-MIT-orange.svg?style=for-the-badge)](LICENSE)

---

## 📌 About MiniKernel

**MiniKernel** provides a hands-on, simulated environment for understanding how operating system kernels manage CPU resources, process lifecycles, and scheduling policies. Instead of treating scheduling algorithms as abstract mathematical formulas, MiniKernel models actual CPU time progression, process state transitions, and context switching across five classic scheduling strategies.

### 🌟 Core Architecture & Capabilities

- 💻 **Interactive REPL Terminal (`MiniKERNAL>>`)**: A live interactive shell where you can dynamically create processes, configure arrival/burst times, set priorities, trigger CPU scheduling runs, and inspect step-by-step Gantt charts.
- 🔄 **Process Control Block (PCB)**: Encapsulates essential process metadata including Process ID (`PID`), Arrival Time, Burst Time, Remaining Time, Priority, and standard OS state transitions (`NEW` ➔ `READY` ➔ `RUNNING` ➔ `WAITING` ➔ `TERMINATED`).
- 🚦 **Ready Queue Subsystem**: A dedicated scheduling queue wrapper designed to manage process arrival buffering and FIFO queue operations safely.
- ⚡ **Five Complete CPU Schedulers**:
  1. **First-Come, First-Served (FCFS)**: Non-preemptive scheduling based strictly on process arrival times.
  2. **Shortest Job First (SJF)**: Non-preemptive scheduling selecting the process with the smallest initial burst time.
  3. **Shortest Remaining Time First (SRTF)**: Preemptive scheduling continuously picking the job with the shortest remaining burst time at each clock tick.
  4. **Round Robin (RR)**: Time-sliced preemptive scheduling using a configurable time quantum.
  5. **Priority Scheduling**: Non-preemptive priority-driven scheduling (lower numerical priority = higher execution precedence).
- 📊 **Visual ASCII Gantt Chart Renderer**: Renders clear visual timelines highlighting process execution order, context switches, and CPU `IDLE` periods.
- 📐 **Exact Metric Analytics**: Calculates key OS metrics for every process and computes overall simulation averages:
  $$\text{Turnaround Time} = \text{End Time} - \text{Arrival Time}$$
  $$\text{Waiting Time} = \text{Turnaround Time} - \text{Burst Time}$$
  $$\text{Response Time} = \text{First CPU Start Time} - \text{Arrival Time}$$

---

## 📂 Project Architecture

```text
MINIKERNAL/
├── CMakeLists.txt              # Cross-platform CMake build configuration
├── README.md                   # Project overview & architectural guide
├── .gitignore                  # Git workspace ignore file
│
└── src/
    ├── main.cpp                # Main entry point (launches Shell REPL)
    │
    ├── shell/                  # Interactive CLI Shell Subsystem
    │   ├── shell.h             # Shell class declaration & command dispatcher
    │   └── shell.cpp           # REPL command loop, input validation, & screen output
    │
    ├── scheduler/              # CPU Scheduling & Ready Queue Subsystem
    │   ├── scheduler.h         # Scheduler class & scheduleResult data structure
    │   ├── scheduler.cpp       # FCFS, SJF, SRTF, Round Robin & Priority logic
    │   ├── Ready_queue.h       # Custom Ready Queue header interface
    │   └── Ready_queue.cpp     # Ready Queue operations (push, pop, state checks)
    │
    ├── gantt/                  # Gantt Chart Visualization Subsystem
    │   ├── gantt.h             # Gantt renderer header interface
    │   └── gantt.cpp           # ASCII timeline block renderer & IDLE gap renderer
    │
    ├── process/                # Process Management Subsystem
    │   ├── process.h           # Process PCB class declaration & Process_State enum
    │   └── process.cpp         # Process constructor & PCB getter/setter methods
    │
    └── kernal/                 # Core Kernel Module Interface
        ├── kernal.h            # Kernel header interface
        └── kernal.cpp          # Kernel initialization module
```

---

## 🛠️ Quickstart & Build Instructions

### Prerequisites
- **C++17 Compatible Compiler** (`g++ 7+`, `clang++ 5+`, or `MSVC 2019+`)
- **CMake** (v3.10 or higher)

### 🔨 Compilation Steps

1. **Clone the Repository**:
   ```bash
   git clone https://github.com/AAYUSHBAMBAL/MINIKERNAL.git
   cd MINIKERNAL
   ```

2. **Generate Build System**:
   ```bash
   cmake -B build -G "MinGW Makefiles"
   ```
   *(On Linux / macOS, simply run `cmake -B build`)*

3. **Build Executable**:
   ```bash
   cmake --build build
   ```

4. **Run MiniKernel**:
   ```bash
   ./build/MiniKERNAL.exe
   ```

---

## 💻 Interactive Shell Command Reference

When you start MiniKernel, you enter the interactive REPL prompt (`MiniKERNAL>>`):

- **`create`**: Prompts to add a new process (requires PID, Arrival Time, Burst Time, and Priority). Includes built-in validation for duplicate PIDs and negative times.
- **`list`**: Displays a table of all created processes with their arrival, burst, priority, and current PCB state.
- **`FCFS`**: Executes First-Come, First-Served scheduling and immediately displays the resulting Gantt chart.
- **`SJF`**: Executes non-preemptive Shortest Job First scheduling.
- **`SRTF`**: Executes preemptive Shortest Remaining Time First scheduling.
- **`RR`**: Prompts for a Time Quantum (e.g. `2`) and executes Round Robin scheduling.
- **`Priority`**: Executes non-preemptive Priority scheduling (processes with smaller priority numbers run first).
- **`result`**: Displays detailed process timing metrics (Start, End, Turnaround, Waiting, Response times) along with overall averages.
- **`gantt`**: Renders the ASCII CPU execution Gantt chart for the last executed simulation run.
- **`reset`**: Resets all processes and scheduler state back to initial conditions so you can run a different algorithm on the same process set.
- **`clear`**: Clears the terminal screen.
- **`help`**: Shows available commands.
- **`exit`**: Shuts down the MiniKernel shell.

---

## 🖥️ Live Terminal Session Example

```text
========================================
          MiniKERNAL V1 Shell           
========================================
Type 'help' to see available commands.

MiniKERNAL>> create
Enter the PID: 1
Enter the Arrival time: 0
Enter the Burst time: 5
Enter the Priority: 3

Process created successfully.

MiniKERNAL>> create
Enter the PID: 2
Enter the Arrival time: 0
Enter the Burst time: 3
Enter the Priority: 1

Process created successfully.

MiniKERNAL>> create
Enter the PID: 3
Enter the Arrival time: 0
Enter the Burst time: 1
Enter the Priority: 2

Process created successfully.

MiniKERNAL>> Priority

[+] Executing Priority Scheduling...

Priority scheduling completed.
Total Simulation Time: 9 units


================================================================================
                              CPU GANTT CHART                                   
================================================================================
+----------+----------+----------+
|    P2    |    P3    |    P1    |
+----------+----------+----------+
0          3          4          9          
================================================================================

MiniKERNAL>> result

================================================================================
PID     Arrival   Burst   Start   End     Turnaround    Waiting   Response  
--------------------------------------------------------------------------------
1       0         5       4       9       9             4         4         
2       0         3       0       3       3             0         0         
3       0         1       3       4       4             3         3         
================================================================================
Total Simulation Time : 9.00 units
Average Waiting Time  : 2.33 units
Average Turnaround    : 5.33 units
Average Response      : 2.33 units
================================================================================
```

---

## 🗺️ Project Roadmap

- [x] **Week 1**: Core PCB State Machine, Ready Queue Subsystem, FCFS Scheduler, Gantt Chart Renderer & Interactive REPL Shell V1
- [x] **Week 2**: Full CPU Scheduler Suite (SJF, Preemptive SRTF, Round Robin with configurable quantum, and Priority Scheduling) with comprehensive edge-case handling & input validation
- [ ] **Week 3**: Memory Management Subsystem (First Fit, Best Fit, Worst Fit allocation strategies)
- [ ] **Week 4**: Virtual Memory & Page Replacement Algorithms (LRU, FIFO, Optimal)
- [ ] **Week 5**: Virtual File System (VFS Tree Nodes, File handles, Directory traversal)

---

## 👤 Author

**Aayush Bambal**
- GitHub: [@AAYUSHBAMBAL](https://github.com/AAYUSHBAMBAL)
- Repository: [MINIKERNAL](https://github.com/AAYUSHBAMBAL/MINIKERNAL)

---

## 📜 License

This project is open-source and available under the [MIT License](LICENSE).
