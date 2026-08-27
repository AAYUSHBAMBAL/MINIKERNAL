# 📂 MiniKernel — File Structure by Master Version

This document defines how the **MiniKERNAL** directory structure evolves step by step through each version of the master roadmap.

---

## 🏁 Final Structure (Target at V4 Completion)

```text
minikernel/
├── CMakeLists.txt              # Build configuration manifest
├── README.md                   # Project overview & architectural guide
├── MiniKernel_Roadmap_8Weeks.md# Frozen master roadmap document
├── MiniKernel_File_Structure.md# File structure evolution reference
├── .gitignore                  # Git workspace ignore file
│
├── src/
│   ├── main.cpp                # Minimal entry point (launches Shell REPL)
│   │
│   ├── kernel/                 # Kernel & System Call Subsystem
│   │   ├── Kernel.h/.cpp       # Central coordinator kernel
│   │   └── Syscall.h/.cpp      # System Call Abstraction Interface
│   │
│   ├── shell/                  # Interactive Shell Subsystem
│   │   ├── Shell.h
│   │   └── Shell.cpp
│   │
│   ├── process/                # Process Control Block & Lifecycle
│   │   ├── Process.h
│   │   └── Process.cpp
│   │
│   ├── scheduler/              # CPU Scheduling & Ready Queue
│   │   ├── Scheduler.h          # Abstract Scheduler interface
│   │   ├── Ready_queue.h/.cpp   # Ready Queue wrapper
│   │   ├── FCFSScheduler.h/.cpp
│   │   ├── SJFScheduler.h/.cpp
│   │   ├── SRTFScheduler.h/.cpp
│   │   ├── RoundRobinScheduler.h/.cpp
│   │   └── PriorityScheduler.h/.cpp
│   │
│   ├── gantt/                  # Visual Gantt Chart Subsystem
│   │   ├── gantt.h
│   │   └── gantt.cpp
│   │
│   ├── memory/                 # Physical RAM Manager
│   │   ├── MemoryManager.h/.cpp
│   │   └── MemoryBlock.h
│   │
│   ├── filesystem/             # Virtual File System (VFS)
│   │   ├── VFSNode.h            # Base node interface
│   │   ├── File.h/.cpp
│   │   ├── Directory.h/.cpp
│   │   └── FileSystem.h/.cpp    # Path resolution & tree root
│   │
│   ├── virtualmemory/          # Paging & Page Replacement
│   │   ├── PageTable.h/.cpp
│   │   ├── Frame.h
│   │   ├── FIFOReplacement.h/.cpp
│   │   └── LRUReplacement.h/.cpp (O(1) HashMap + Doubly LinkedList)
│   │
│   ├── deadlock/               # Resource Management & Cycle Detection
│   │   ├── Resource.h
│   │   ├── ResourceManager.h/.cpp
│   │   └── WaitForGraph.h/.cpp  # DFS Cycle Detection
│   │
│   ├── concurrency/            # Threading & Synchronization
│   │   ├── ThreadedCounter.h/.cpp
│   │   └── ProducerConsumer.h/.cpp
│   │
│   ├── ipc/                    # Inter-Process Communication
│   │   └── IPCManager.h/.cpp    # Message Queue & Pipe simulation
│   │
│   └── persistence/            # SQLite Session Storage
│       ├── Database.h/.cpp      # SQLite C/C++ API wrapper
│       └── schema.sql           # Database schema
│
├── tests/                      # Automated Unit Test Suite
│   ├── test_scheduler.cpp
│   ├── test_memory.cpp
│   ├── test_filesystem.cpp
│   ├── test_virtualmemory.cpp
│   └── test_deadlock.cpp
│
└── docs/                       # Architecture & Design Documents
    └── architecture.md
```

---

## 📈 Stage-by-Stage File Growth

### Current State (V1 - CPU Scheduling Suite)
```text
src/
├── main.cpp
├── kernal/
│   ├── kernal.h
│   └── kernal.cpp
├── process/
│   ├── process.h
│   └── process.cpp
├── scheduler/
│   ├── scheduler.h
│   ├── scheduler.cpp
│   ├── Ready_queue.h
│   └── Ready_queue.cpp
├── gantt/
│   ├── gantt.h
│   └── gantt.cpp
└── shell/
    ├── shell.h
    └── shell.cpp
```

---

## 📌 Architectural Guidelines

1. **Keep `main.cpp` minimal**: `main.cpp` should only instantiate `Shell` or `Kernel` and call `start()`.
2. **One Class per File Pair**: Avoid god-files; decouple subsystems into header (`.h`) and implementation (`.cpp`) files.
3. **No Unused Code**: Clean up unused headers, dead functions, and stub files.
