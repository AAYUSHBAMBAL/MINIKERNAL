# MiniKernel 🖥️⚙️

A lightweight simulated Operating System Kernel built in modern **C++17** using **CMake**.

[![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![Build System](https://img.shields.io/badge/CMake-3.10%2B-brightgreen.svg)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-orange.svg)](LICENSE)

---

## 📌 Project Overview

**MiniKernel** is a simulated operating system kernel designed to demonstrate core OS concepts such as:
- **Kernel Subsystem**: Kernel initialization and port monitoring (`kernal.h`/`kernal.cpp`).
- **Process Management & PCB**: Tracking Process ID (PID), arrival time, burst time, remaining time, priority, and process states (`NEW`, `READY`, `RUNNING`, `WAITING`, `TERMINATED`).
- **CPU Scheduling Queue**: Managing process state transitions and execution queues using a custom `Ready_queue` queue wrapper.
- **FCFS CPU Scheduler**: Implementing First-Come, First-Served scheduling algorithm calculating start time, end time, turnaround time, waiting time, and response time.
- **Modular CMake Build Architecture**: Structuring C++ subsystems into clean, decoupled components.

---

## 📂 Project Structure

```
minikernel/
├── CMakeLists.txt              # CMake build configuration
├── README.md                   # Project documentation
├── .gitignore                  # Git ignore rules
│
├── src/
│   ├── main.cpp                # Execution entry point & test runner
│   │
│   ├── kernal/
│   │   ├── kernal.h            # Kernel header definition
│   │   └── kernal.cpp          # Kernel initialization module
│   │
│   ├── process/
│   │   ├── process.h           # Process class & Process_State enum
│   │   └── process.cpp         # Process constructor & member methods
│   │
│   └── scheduler/
│       ├── Ready_queue.h       # Ready Queue data structure declaration
│       ├── Ready_queue.cpp     # Ready Queue methods (push, pop, display)
│       ├── scheduler.h         # CPU Scheduler class & result structures
│       └── scheduler.cpp       # FCFS scheduling implementation
```

---

## 🚀 Getting Started

### Prerequisites
- **C++17 Compiler** (`g++`, `clang++`, or `MSVC`)
- **CMake** (v3.10 or higher)
- **Make** or **Ninja** build tool

---

### 🛠️ Building & Running with CMake

1. **Clone the repository**:
   ```bash
   git clone https://github.com/AAYUSHBAMBAL/MINIKERNAL.git
   cd MINIKERNAL
   ```

2. **Configure the build using CMake**:
   ```bash
   cmake -B build -G "MinGW Makefiles"
   ```

3. **Build the executable**:
   ```bash
   cmake --build build
   ```

4. **Run MiniKernel**:
   ```bash
   ./build/MiniKERNAL.exe
   ```

---

## 📊 Sample Execution Output

```text
=================================================================================
                        MiniKernel - FCFS CPU Scheduler                          
=================================================================================

[+] Kernel Status: kernal is running on port 1111

[+] Loading Processes into Scheduler...
Total Processes Loaded: 4

[+] Executing First-Come, First-Served (FCFS) Scheduling...

---------------------------------------------------------------------------------
PID     Arrival     Burst     Start     End       Turnaround    Waiting   Response  
---------------------------------------------------------------------------------
1       0           5         0         5         5             0         0         
2       1           3         5         8         7             4         4         
3       2           8         8         16        14            6         6         
4       3           6         16        22        19            13        13        
---------------------------------------------------------------------------------
Total Simulation Time : 22 units
Average Waiting Time  : 5.75 units
Average Turnaround    : 11.25 units
=================================================================================
```

---

## 👤 Author
- **Aayush Bambal** ([@AAYUSHBAMBAL](https://github.com/AAYUSHBAMBAL))
