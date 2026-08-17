# MiniKernel — File Structure by Week/Version

How the project folder should grow, week by week. Start minimal, add files only when the version that needs them begins — don't pre-create empty files for features you haven't built yet, it just creates clutter and half-finished stubs you'll forget about.

---

## Final Structure (what it looks like by Week 8)

```
minikernel/
├── CMakeLists.txt
├── README.md
├── .gitignore
│
├── src/
│   ├── main.cpp
│   │
│   ├── kernel/
│   │   ├── Kernel.h
│   │   ├── Kernel.cpp
│   │   ├── Shell.h
│   │   └── Shell.cpp
│   │
│   ├── process/
│   │   ├── Process.h
│   │   └── Process.cpp
│   │
│   ├── scheduler/
│   │   ├── Scheduler.h          (abstract base)
│   │   ├── FCFSScheduler.h/.cpp
│   │   ├── SJFScheduler.h/.cpp
│   │   ├── SRTFScheduler.h/.cpp
│   │   ├── RoundRobinScheduler.h/.cpp
│   │   └── PriorityScheduler.h/.cpp
│   │
│   ├── memory/
│   │   ├── MemoryManager.h
│   │   ├── MemoryManager.cpp
│   │   └── MemoryBlock.h
│   │
│   ├── filesystem/
│   │   ├── FileSystemNode.h     (base class)
│   │   ├── File.h/.cpp
│   │   ├── Directory.h/.cpp
│   │   └── FileSystem.h/.cpp    (owns the root, path resolution)
│   │
│   ├── virtualmemory/
│   │   ├── PageTable.h/.cpp
│   │   ├── Frame.h
│   │   ├── FIFOReplacement.h/.cpp
│   │   └── LRUReplacement.h/.cpp
│   │
│   ├── deadlock/
│   │   ├── Resource.h
│   │   ├── ResourceManager.h/.cpp
│   │   └── WaitForGraph.h/.cpp
│   │
│   ├── concurrency/
│   │   ├── ThreadedCounter.h/.cpp
│   │   └── ProducerConsumer.h/.cpp
│   │
│   └── persistence/
│       ├── Database.h/.cpp      (SQLite wrapper)
│       └── schema.sql
│
├── tests/
│   ├── test_scheduler.cpp
│   ├── test_memory.cpp
│   ├── test_filesystem.cpp
│   ├── test_virtualmemory.cpp
│   └── test_deadlock.cpp
│
├── scripts/
│   └── demo_session.txt          (script-mode command file for reproducible demos)
│
└── docs/
    └── architecture.md           (diagram + design notes, feeds your README)
```

**Why organized this way:** each folder = one subsystem = one thing you can describe independently in an interview ("let's talk about my scheduler folder"). It also mirrors the class list from the spec doc directly, so there's no translation step between "what I designed" and "where the code lives."

---

## Week-by-Week Build Order

### Week 1 — Skeleton + Process + FCFS
```
minikernel/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── kernel/Kernel.h/.cpp
│   ├── kernel/Shell.h/.cpp
│   ├── process/Process.h/.cpp
│   └── scheduler/Scheduler.h
│               scheduler/FCFSScheduler.h/.cpp
```
- `main.cpp` — just calls `Kernel::run()`, keep it to ~10 lines
- `Kernel.h/.cpp` — owns the process table (`std::vector<Process>`), routes parsed commands to subsystems
- `Shell.h/.cpp` — reads a line, splits into command + args, hands off to `Kernel`
- `Process.h/.cpp` — pid, name, burstTime, arrivalTime, state, waitingTime, turnaroundTime, and their getters
- `Scheduler.h` — abstract class with a pure virtual `run(vector<Process>&)`
- `FCFSScheduler.h/.cpp` — first concrete implementation

**Note:** set up CMake now, even though it feels early — it saves pain once you have 6+ folders.

### Week 2 — More Schedulers
```
+ scheduler/SJFScheduler.h/.cpp
+ scheduler/SRTFScheduler.h/.cpp
+ scheduler/RoundRobinScheduler.h/.cpp
+ scheduler/PriorityScheduler.h/.cpp
```
- Each new file is one more `Scheduler` subclass — no changes needed to `Process` or `Kernel` beyond a switch/factory to pick the algorithm. This is the payoff of the abstract base class from Week 1.
- Add a `compare` command in `Kernel.cpp` that loops through all registered schedulers.

### Week 3 — Memory Manager
```
+ memory/MemoryManager.h/.cpp
+ memory/MemoryBlock.h
```
- `MemoryBlock.h` — small struct: start, size, owner pid, free/used flag
- `MemoryManager.cpp` — holds `std::vector<MemoryBlock>`, implements First/Best/Worst Fit as separate methods

### Week 4 — Filesystem
```
+ filesystem/FileSystemNode.h
+ filesystem/File.h/.cpp
+ filesystem/Directory.h/.cpp
+ filesystem/FileSystem.h/.cpp
```
- `FileSystemNode.h` — abstract base with a `name` and `parent` pointer, so `File` and `Directory` share an interface
- `Directory.h/.cpp` — holds `std::unordered_map<std::string, FileSystemNode*>` for children
- `FileSystem.h/.cpp` — owns the root directory, tracks "current directory," does path resolution (this is where the recursion lives)

### Week 5 — Virtual Memory
```
+ virtualmemory/PageTable.h/.cpp
+ virtualmemory/Frame.h
+ virtualmemory/FIFOReplacement.h/.cpp
+ virtualmemory/LRUReplacement.h/.cpp
```
- `PageTable.cpp` — maps page numbers to frame numbers, tracks valid/invalid bits
- `LRUReplacement.cpp` — the file where your `std::list` + `std::unordered_map` combo lives; this is the single trickiest file in the whole codebase, budget extra time for it

### Week 6 — Deadlock Detection
```
+ deadlock/Resource.h
+ deadlock/ResourceManager.h/.cpp
+ deadlock/WaitForGraph.h/.cpp
```
- `Resource.h` — small struct: name, holder pid (or none)
- `ResourceManager.cpp` — tracks request/hold/release events per process
- `WaitForGraph.cpp` — builds adjacency list from ResourceManager's state, runs DFS cycle detection

### Week 7 — Real Concurrency
```
+ concurrency/ThreadedCounter.h/.cpp
+ concurrency/ProducerConsumer.h/.cpp   (optional)
```
- `ThreadedCounter.cpp` — spawns real `std::thread`s, has a `--sync=mutex` flag toggling whether a `std::mutex` guards the shared counter, so you can demo both the race condition and the fix from the same code path

### Week 8 — Persistence, Tests, Docs
```
+ persistence/Database.h/.cpp
+ persistence/schema.sql
+ tests/ (all test files)
+ scripts/demo_session.txt
+ docs/architecture.md
+ README.md (finalized)
```
- `schema.sql` — your `CREATE TABLE` statements: `processes`, `filesystem_nodes` (with `parent_id`), `memory_blocks`, `resources`
- `Database.cpp` — thin wrapper around the SQLite C API (or `sqlite_modern_cpp` if you want a nicer interface), with `save()`/`load()` methods called from `Kernel`
- `tests/` — one file per subsystem, using Catch2 or GoogleTest
- `docs/architecture.md` — the diagram from the spec doc, plus any decisions you changed along the way (worth noting *why* you changed them — that's good interview material too)

---

## A Few File-Structure Habits Worth Keeping Throughout

- **One class = one header + one cpp**, except tiny structs (`MemoryBlock`, `Resource`) which can live header-only.
- **Keep `main.cpp` almost empty.** All real logic belongs in `Kernel` or below — this makes the codebase easier to navigate and easier to test.
- **Don't let `Kernel.cpp` become a god-file.** By week 6 it'll be tempting to cram every command's logic directly into `Kernel::handleCommand()`. Keep `Kernel` as a router; the actual logic should live in the subsystem classes.
- **Commit after every week**, tagged (`v0.1`, `v0.2`, etc.) — since your roadmap is already version-based, your git history should mirror it. This alone is a nice thing to point to later: a commit history that shows deliberate, incremental systems-building.
