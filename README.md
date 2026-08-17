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
- **Edge Case Verification Suite**: Comprehensive test suite covering Idle CPU, Equal Arrival, Single Process, During Execution Arrival, and Empty Queue scenarios.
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
│   ├── main.cpp                # Execution entry point & test checklist runner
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

## 📊 FCFS Test Checklist & Output Matrix

| Test Case | Input Processes | Expected Order | Total Time | Avg WT | Avg TAT | Avg RT | Status |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Idle CPU** | `P1(3,5)` | `P1` | 8 | 0.00 | 5.00 | 0.00 | `[PASS]` |
| **Equal Arrival** | `P1(0,5), P2(0,3), P3(0,2)` | `P1->P2->P3` | 10 | 4.33 | 7.67 | 4.33 | `[PASS]` |
| **Single** | `P1(0,7)` | `P1` | 7 | 0.00 | 7.00 | 0.00 | `[PASS]` |
| **During Execution** | `P1(0,10), P2(2,3), P3(4,2)` | `P1->P2->P3` | 15 | 5.67 | 10.67 | 5.67 | `[PASS]` |
| **Empty** | `None` | `None` | 0 | 0.00 | 0.00 | 0.00 | `[PASS]` |

```text
====================================================================================================
                                  COMPACT FCFS TEST CHECKLIST MATRIX                                 
====================================================================================================
Test              Processes                   Order           Total Time  Avg WT    Avg TAT   Avg RT    Status  
----------------------------------------------------------------------------------------------------
Idle CPU          P1(3,5)                     P1              8           0.00      5.00      0.00      [PASS]  
Equal Arrival     P1(0,5), P2(0,3), P3(0,2)   P1->P2->P3      10          4.33      7.67      4.33      [PASS]  
Single            P1(0,7)                     P1              7           0.00      7.00      0.00      [PASS]  
During Execution  P1(0,10), P2(2,3), P3(4,2)  P1->P2->P3      15          5.67      10.67     5.67      [PASS]  
Empty             None                        None            0           0.00      0.00      0.00      [PASS]  
====================================================================================================
 Final Summary: 5 / 5 Test Cases Passed!
====================================================================================================
```

---

## 👤 Author
- **Aayush Bambal** ([@AAYUSHBAMBAL](https://github.com/AAYUSHBAMBAL))
