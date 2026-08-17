# MiniKernel 🖥️⚙️

A modular, lightweight C++17 **Operating System Kernel Simulator** with an interactive CLI Shell interface, Process Control Block (PCB) management, custom Ready Queue structures, and a First-Come, First-Served (FCFS) CPU Scheduler.

[![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-blue.svg?style=for-the-badge&logo=cplusplus)](https://isocpp.org/)
[![Build System](https://img.shields.io/badge/CMake-3.10%2B-brightgreen.svg?style=for-the-badge&logo=cmake)](https://cmake.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg?style=for-the-badge)](https://github.com/AAYUSHBAMBAL/MINIKERNAL)
[![License](https://img.shields.io/badge/License-MIT-orange.svg?style=for-the-badge)](LICENSE)

---

## 📌 Executive Overview

**MiniKernel** is designed to model and simulate core operating system concepts in modern C++17. It provides a modular architecture where separate OS subsystems (Kernel, Process PCB, Ready Queue, CPU Scheduler, and Interactive Shell) communicate through clean interfaces.

### ✨ Key Architecture Features
- 💻 **Interactive CLI Shell**: Real-time REPL command environment (`MiniKERNAL>>`) supporting live process creation, process table listing, scheduling execution, and metrics reports.
- 🔄 **Process Control Block (PCB)**: Tracks Process ID (PID), Arrival Time, Burst Time, Remaining Time, Priority, and Process State lifecycle (`NEW`, `READY`, `RUNNING`, `WAITING`, `TERMINATED`).
- 🚦 **Ready Queue Subsystem**: A dedicated CPU scheduling queue wrapper handling process state transitions safely.
- ⚡ **FCFS CPU Scheduler**: First-Come, First-Served CPU scheduling algorithm featuring CPU idle period detection, automatic arrival sorting, and exact metric calculations:
  $$\text{Turnaround Time} = \text{End Time} - \text{Arrival Time}$$
  $$\text{Waiting Time} = \text{Turnaround Time} - \text{Burst Time}$$
  $$\text{Response Time} = \text{Start Time} - \text{Arrival Time}$$
- 🛠️ **Cross-Platform CMake Architecture**: Decoupled CMake build pipeline ensuring compatibility across Windows (MinGW/MSVC), Linux (GCC/Clang), and macOS.

---

## 📂 Project Architecture & Directory Structure

```text
MINIKERNAL/
├── CMakeLists.txt              # CMake cross-platform build manifest
├── README.md                   # Detailed project documentation
├── .gitignore                  # Git workspace ignore configuration
│
└── src/
    ├── main.cpp                # Application entry point (Launches Shell REPL)
    │
    ├── shell/                  # Interactive Shell Subsystem
    │   ├── shell.h             # Shell class declaration & command dispatcher
    │   └── shell.cpp           # REPL loop, input validation, & screen formatter
    │
    ├── scheduler/              # CPU Scheduling Subsystem
    │   ├── scheduler.h         # Scheduler class & scheduleResult structures
    │   ├── scheduler.cpp       # FCFS scheduling logic & metric calculations
    │   ├── Ready_queue.h       # Ready Queue data structure header
    │   └── Ready_queue.cpp     # Ready Queue methods (push, pop, display)
    │
    ├── process/                # Process Management Subsystem
    │   ├── process.h           # process PCB class & Process_State enum
    │   └── process.cpp         # Process constructor & member methods
    │
    └── kernal/                 # Core Kernel Subsystem
        ├── kernal.h            # Kernel header interface
        └── kernal.cpp          # Kernel status & port initialization module
```

---

## 🛠️ Build & Installation Guide

### Prerequisites
- **C++17 Compatible Compiler** (`g++ 7+`, `clang++ 5+`, or `MSVC 2019+`)
- **CMake** (v3.10 or higher)
- **Build Tool** (`MinGW Makefiles`, `Unix Makefiles`, or `Ninja`)

### 🔨 Step-by-Step Compilation

1. **Clone the Repository**:
   ```bash
   git clone https://github.com/AAYUSHBAMBAL/MINIKERNAL.git
   cd MINIKERNAL
   ```

2. **Configure CMake Project**:
   ```bash
   cmake -B build -G "MinGW Makefiles"
   ```

3. **Compile the Executable**:
   ```bash
   cmake --build build
   ```

4. **Launch MiniKernel Shell**:
   ```bash
   ./build/MiniKERNAL.exe
   ```

---

## 💻 MiniKernel Shell Command Reference

When you start MiniKernel, you enter the interactive shell terminal (`MiniKERNAL>>`):

| Command | Description | Example Usage |
| :--- | :--- | :--- |
| **`create`** | Interactively prompts for PID, Arrival Time, Burst Time, and Priority to create a process | `create` |
| **`list`** | Displays a formatted table of all created processes and their current states | `list` |
| **`FCFS`** | Runs the First-Come, First-Served CPU Scheduling algorithm | `FCFS` |
| **`result`** | Prints comprehensive scheduling metrics (Start/End Time, WT, TAT, RT, Averages) | `result` |
| **`reset`** | Resets the scheduler and process states back to `NEW` for re-execution | `reset` |
| **`clear`** | Clears the terminal screen (`cls` on Windows, ANSI sequence on Unix) | `clear` |
| **`help`** | Displays the list of available commands | `help` |
| **`exit`** | Safely shuts down the MiniKernel shell | `exit` |

---

## 📊 FCFS Edge Cases Test Matrix

MiniKernel has been rigorously verified against standard OS scheduling edge cases:

| Test Scenario | Processes | Execution Order | Total Time | Avg WT | Avg TAT | Avg RT | Verification |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **Idle CPU** | `P1(Arrival: 3, Burst: 5)` | `P1` | 8 | 0.00 | 5.00 | 0.00 | `[PASS]` |
| **Equal Arrival** | `P1(0,5), P2(0,3), P3(0,2)` | `P1 -> P2 -> P3` | 10 | 4.33 | 7.67 | 4.33 | `[PASS]` |
| **Single Process** | `P1(0,7)` | `P1` | 7 | 0.00 | 7.00 | 0.00 | `[PASS]` |
| **Arrival During Exec** | `P1(0,10), P2(2,3), P3(4,2)` | `P1 -> P2 -> P3` | 15 | 5.67 | 10.67 | 5.67 | `[PASS]` |
| **Empty Queue** | `None` | `None` | 0 | 0.00 | 0.00 | 0.00 | `[PASS]` |

---

## 🖥️ Live Terminal Session Example

```text
========================================
          MiniKERNAL V1 Shell           
========================================
Type 'help' to see available commands.

MiniKERNAL>> create
Enter the PID: 1
Enter the Arrival time: 2
Enter the Burst time: 5
Enter the Priority: 1

Process created successfully.

MiniKERNAL>> list

------------------------------------------------------------
PID     Arrival     Burst     Priority  State
------------------------------------------------------------
1       2           5         1         NEW
------------------------------------------------------------

MiniKERNAL>> FCFS

[+] Executing FCFS Scheduling...

FCFS scheduling completed.
Total Simulation Time: 7 units

MiniKERNAL>> result

================================================================================
PID     Arrival   Burst   Start   End     Turnaround    Waiting   Response  
--------------------------------------------------------------------------------
1       2         5       2       7       5             0         0         
================================================================================
Total Simulation Time : 7.00 units
Average Waiting Time  : 0.00 units
Average Turnaround    : 5.00 units
Average Response      : 0.00 units
================================================================================

MiniKERNAL>> exit
Shutting down MiniKERNAL...
```

---

## 🗺️ Project Roadmap

- [x] **Week 1**: Core Process PCB, Ready Queue, FCFS Scheduler & Interactive Shell V1
- [ ] **Week 2**: Additional CPU Schedulers (SJF, Round Robin, Priority Scheduling)
- [ ] **Week 3**: Memory Management Subsystem (First Fit, Best Fit, Worst Fit)
- [ ] **Week 4**: Virtual Memory & Page Replacement Algorithms (LRU, FIFO)
- [ ] **Week 5**: Virtual File System (VFS Node Directory Tree)

---

## 👤 Author

**Aayush Bambal**
- GitHub: [@AAYUSHBAMBAL](https://github.com/AAYUSHBAMBAL)
- Repository: [MINIKERNAL](https://github.com/AAYUSHBAMBAL/MINIKERNAL)

---

## 📜 License

This project is open-source and available under the [MIT License](LICENSE).
