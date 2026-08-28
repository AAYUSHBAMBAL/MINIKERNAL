# 📂 MiniKernel — Official File Structure (v2, Architecture-Fixed)

> Updated to match the architecture-fixed roadmap v2. Every file lives in the folder it conceptually belongs to. Each folder = one subsystem = one thing you can describe independently in an interview.

---

## 🏁 Final Target Structure (at V4 completion)

```text
minikernal/
├── CMakeLists.txt
├── README.md
├── MiniKernel_Roadmap_8Weeks.md        # Frozen master roadmap
├── MiniKernel_File_Structure.md        # This file
├── .gitignore
│
├── config/
│   └── kernel.config.json              # RAM size, default quantum, page size, frame count
│
├── src/
│   ├── main.cpp                        # ~10 lines: construct Kernel, call run()
│   │
│   ├── kernel/
│   │   ├── Kernel.h/.cpp               # Syscall interface + command dispatch table + owns all managers
│   │   ├── Shell.h/.cpp                # Reads input, parses, calls Kernel syscalls
│   │   ├── KernelLog.h/.cpp            # dmesg-style event log (built in V1.2)
│   │   └── Config.h/.cpp              # Loads config/kernel.config.json
│   │
│   ├── process/
│   │   ├── Process.h/.cpp             # PCB: PID, arrival, burst, remaining, priority, state, times
│   │   └── ProcessTable.h/.cpp        # vector<unique_ptr<Process>>, injected into Scheduler
│   │
│   ├── scheduler/
│   │   ├── Scheduler.h                # Abstract base with pure virtual run()
│   │   ├── SchedulerFactory.h/.cpp    # createScheduler(Algorithm) → unique_ptr<Scheduler>
│   │   ├── ExecutionSlice.h           # Data-only struct returned by Scheduler::run()
│   │   ├── GanttPrinter.h/.cpp        # ASCII/colored Gantt chart — never prints inside logic
│   │   ├── FCFSScheduler.h/.cpp
│   │   ├── SJFScheduler.h/.cpp
│   │   ├── SRTFScheduler.h/.cpp
│   │   ├── RoundRobinScheduler.h/.cpp
│   │   └── PriorityScheduler.h/.cpp
│   │
│   ├── memory/
│   │   ├── MemoryManager.h/.cpp
│   │   ├── MemoryBlock.h              # Struct: start, size, owner PID, free flag
│   │   └── AllocationStrategy.h/.cpp  # FirstFit/BestFit/WorstFit behind one interface
│   │
│   ├── vfs/
│   │   ├── VFSNode.h                  # Abstract base: name, parent pointer
│   │   ├── File.h/.cpp
│   │   ├── Directory.h/.cpp           # unordered_map<string, unique_ptr<VFSNode>>
│   │   └── VFS.h/.cpp                 # Root, cwd, path resolution (recursion lives here)
│   │
│   ├── virtualmemory/
│   │   ├── PageTable.h/.cpp
│   │   ├── Frame.h                    # Struct: frame index, loaded page, dirty bit
│   │   ├── AddressTranslator.h/.cpp   # Virtual → Physical translation
│   │   ├── FIFOReplacement.h/.cpp
│   │   └── LRUReplacement.h/.cpp      # unordered_map + std::list (O(1) all ops)
│   │
│   ├── deadlock/
│   │   ├── Resource.h                 # Struct: name, holder PID
│   │   ├── ResourceManager.h/.cpp     # Request/hold/release tracking
│   │   ├── WaitForGraph.h/.cpp        # Adjacency list + DFS cycle detection
│   │   └── BankersAlgorithm.h/.cpp    # [STRONG] Available/Allocation/Need/Max
│   │
│   ├── concurrency/
│   │   ├── ThreadedCounter.h/.cpp     # Race condition demo + mutex fix
│   │   ├── ProducerConsumer.h/.cpp    # condition_variable demo [STRONG]
│   │   └── IPCManager.h/.cpp          # Message queues wired to ProducerConsumer [STRONG]
│   │
│   └── persistence/
│       ├── Database.h/.cpp            # SQLite C API wrapper: save()/load()
│       └── schema.sql                 # CREATE TABLE: processes, filesystem_nodes, memory_blocks, resources
│
├── tests/
│   ├── test_scheduler.cpp             # Written in V1
│   ├── test_memory.cpp                # Written in V2
│   ├── test_vfs.cpp                   # Written in V2
│   ├── test_virtualmemory.cpp         # Written in V3
│   └── test_deadlock.cpp             # Written in V3
│
├── scripts/
│   └── demo_session.txt              # Script-mode command file (V4.10 demo replay)
│
└── docs/
    ├── architecture.md               # Diagram + design decisions
    └── benchmark_analysis.md         # "Interesting result" write-up (scheduler/LRU benchmarks)
```

---

## 📈 Stage-by-Stage File Growth

### Current State (V1 in progress — V1.1 through V1.12 done)

```text
src/
├── main.cpp
├── kernal/                 ← will be refactored to kernel/ in V1.2–V1.4
│   ├── kernal.h
│   └── kernal.cpp
├── process/
│   ├── process.h
│   └── process.cpp
├── scheduler/              ← monolithic; will be split into per-algorithm files in V1.7
│   ├── scheduler.h
│   ├── scheduler.cpp
│   ├── Ready_queue.h
│   └── Ready_queue.cpp
├── gantt/                  ← will become GanttPrinter.h/.cpp in V1.13
│   ├── gantt.h
│   └── gantt.cpp
└── shell/
    ├── shell.h
    └── shell.cpp
```

### After V1 completes (V1.13–V1.17)

```text
src/
├── main.cpp
├── kernel/
│   ├── Kernel.h/.cpp         ← syscall interface + dispatch table
│   ├── Shell.h/.cpp
│   ├── KernelLog.h/.cpp
│   └── Config.h/.cpp
├── process/
│   ├── Process.h/.cpp
│   └── ProcessTable.h/.cpp
├── scheduler/
│   ├── Scheduler.h            ← abstract base
│   ├── SchedulerFactory.h/.cpp
│   ├── ExecutionSlice.h
│   ├── GanttPrinter.h/.cpp
│   ├── FCFSScheduler.h/.cpp
│   ├── SJFScheduler.h/.cpp
│   ├── SRTFScheduler.h/.cpp
│   ├── RoundRobinScheduler.h/.cpp
│   └── PriorityScheduler.h/.cpp
tests/
└── test_scheduler.cpp
```

### After V2

```text
+ memory/
    MemoryManager.h/.cpp
    MemoryBlock.h
    AllocationStrategy.h/.cpp
+ vfs/
    VFSNode.h
    File.h/.cpp
    Directory.h/.cpp
    VFS.h/.cpp
tests/
+ test_memory.cpp
+ test_vfs.cpp
```

### After V3

```text
+ virtualmemory/
    PageTable.h/.cpp
    Frame.h
    AddressTranslator.h/.cpp
    FIFOReplacement.h/.cpp
    LRUReplacement.h/.cpp
+ deadlock/
    Resource.h
    ResourceManager.h/.cpp
    WaitForGraph.h/.cpp
    BankersAlgorithm.h/.cpp    (STRONG)
tests/
+ test_virtualmemory.cpp
+ test_deadlock.cpp
```

### After V4

```text
+ concurrency/
    ThreadedCounter.h/.cpp
    ProducerConsumer.h/.cpp    (STRONG)
    IPCManager.h/.cpp          (STRONG)
+ persistence/
    Database.h/.cpp
    schema.sql
+ scripts/
    demo_session.txt
+ docs/
    architecture.md
    benchmark_analysis.md
+ config/
    kernel.config.json
```

---

## 📌 Why This Structure Prevents Mid-Project Pain

| Structural Decision | What It Prevents |
|---|---|
| `KernelLog` built in V1, used everywhere | Debugging V3 paging bugs blind |
| `Kernel.h` = syscalls + dispatch table only | `Kernel.cpp` becoming a 2000-line god-file |
| `SchedulerFactory` / `AllocationStrategy` | `if/else` chains that need editing every time you add an algorithm |
| `ExecutionSlice` + `GanttPrinter` split | Rewriting scheduling logic when you want prettier output later |
| Config loaded from JSON | Hunting hardcoded constants across 5 files to change RAM size |
| Tests written per-version | A scramble to write 5 versions of tests in the V4 final week |
| `unique_ptr` everywhere in ownership containers | Leaks and dangling pointers in process table and VFS tree |

---

## 📌 Commit Convention

Commit and tag after each sub-feature (not just once per version):

```
git commit -m "feat(scheduler): add SchedulerFactory + FCFSScheduler split (v1.7)"
git tag v1.7-scheduler-factory
```

This gives you a git history that mirrors the roadmap — a clear, deliberate progression visible to anyone who reads it.
