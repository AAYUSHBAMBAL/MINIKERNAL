# MiniKernel — Week-Based Roadmap (4 Versions, ~8 Weeks)

Condensed from the original 8-stage plan into **4 versions**, mapped to weeks. Each version bundles related OS concepts together so you're not context-switching every week, and each one is explicitly tagged with the DSA/OOP/OS concept it's built to showcase — since the whole point of this project is proving core CS depth, not shipping features for their own sake.

**Rule stays the same:** don't start the next version until the current one runs cleanly and you can explain every line of it out loud.

---

## V1 — Process Simulation & Scheduling (Weeks 1–2)

**Core CS focus:** OOP (inheritance/polymorphism), Queues, Priority Queues, CPU scheduling theory.

**Week 1**
- Build `Process` class, `Kernel` class, the command shell loop (`run`, `ps`, `exit`, `help`)
- Implement `Scheduler` as an abstract base class
- Implement FCFS as the first concrete scheduler
- Get correct waiting time / turnaround time / response time output

**Week 2**
- Add SJF, SRTF, Round Robin, Priority scheduling as more `Scheduler` subclasses (this is where polymorphism actually earns its place — one interface, five algorithms)
- Add `compare` command to run all algorithms on the same process set and show results side by side
- Text Gantt chart output

**User can do/see by end of V1:**
```
miniOS> run Calculator burst=5 priority=2
miniOS> schedule --algo=SJF
miniOS> compare
```

**Checkpoint before moving on:** all 5 algorithms give textbook-correct numbers on a known example (verify against a worked problem from an OS textbook).

---

## V2 — Memory Manager & Filesystem (Weeks 3–4)

**Core CS focus:** Trees, Hashmaps, Arrays/Vectors, memory allocation theory.

**Week 3**
- `MemoryManager` class simulating fixed-size RAM
- First Fit / Best Fit / Worst Fit allocation strategies
- `mem status` visualization, `kill` to free memory
- Demonstrate and explain external fragmentation

**Week 4**
- `Directory` / `File` tree structure (n-ary tree — each `Directory` holds a hashmap of children for O(1) lookup)
- Commands: `mkdir`, `cd`, `touch`, `write`, `cat`, `ls`, `rm`, `tree`
- Correct path resolution including `..` and nested paths (recursion)

**User can do/see by end of V2:**
```
miniOS> run Browser mem=30
miniOS> mem status
miniOS> mkdir projects && cd projects && touch test.txt
miniOS> tree
```

**Checkpoint:** memory allocation is correct under all 3 strategies; filesystem correctly handles nested mkdir/cd/rm without breaking the tree.

---

## V3 — Virtual Memory & Deadlock Detection (Weeks 5–6)

**Core CS focus:** Linked List + Hashmap (LRU), Graphs, DFS/cycle detection.

**Week 5**
- `PageTable` simulation: process needs more pages than available frames
- FIFO page replacement
- LRU page replacement (the trickiest DSA piece in the whole project — list + hashmap combo for O(1) access/update)
- Fault/hit ratio statistics, `compare` between FIFO and LRU

**Week 6**
- `ResourceManager`: processes request/hold/release simulated resources
- Build the wait-for graph (adjacency list)
- DFS-based cycle detection → `check-deadlock` command reporting the exact cycle

**User can do/see by end of V3:**
```
miniOS> access BigApp page=5
Page fault! Evicting page 2 (LRU)

miniOS> check-deadlock
DEADLOCK DETECTED: Calculator -> Scanner -> Browser -> Printer -> Calculator
```

**Checkpoint:** page fault counts match a known reference-string example; deadlock detection correctly flags constructed deadlocks and correctly clears safe scenarios.

---

## V4 — Real Concurrency, Persistence & Polish (Weeks 7–8)

**Core CS focus:** real OS threading (not simulated), SQL schema design, testing.

**Week 7**
- Real `std::thread` + `std::mutex` — run a shared counter with multiple threads, no lock, show a genuine race condition
- Fix it with a mutex, show corrected output
- Optional: implement Producer-Consumer with `std::condition_variable`

**Week 8**
- Persistence via **SQLite** instead of a flat file: `processes`, `filesystem_nodes` (self-referencing table for the tree), `memory_blocks`, `resources` tables
- `save` / `load` commands
- Add unit tests (Catch2/GoogleTest) for scheduler math, memory allocation, LRU correctness, deadlock detection
- Write the README: architecture diagram, sample session, "what I learned"

**User can do/see by end of V4:**
```
miniOS> run Counter threads=4 --sync=mutex
Final count: 4000 — correct

miniOS> save session1
miniOS> load session1
```

**Checkpoint (final):** kernel state survives a real save/load round-trip via SQLite; race condition demo is reproducible and fixable on command; test suite passes.

---

## Summary Table

| Version | Weeks | Subsystems | Core CS Showcased |
|---|---|---|---|
| V1 | 1–2 | Shell, Process, Scheduling | OOP polymorphism, Queue, Priority Queue |
| V2 | 3–4 | Memory, Filesystem | Tree, Hashmap, allocation strategies |
| V3 | 5–6 | Virtual Memory, Deadlocks | Linked List+Hashmap (LRU), Graph, DFS |
| V4 | 7–8 | Threads, Persistence, Polish | Real concurrency, SQL schema design, testing |

**If 8 weeks is tight:** V1–V2 alone (4 weeks) is already a complete, demoable project covering scheduling + memory + filesystem. V3–V4 are where the project goes from "solid" to "genuinely impressive" — worth the extra 4 weeks if you have them, but not at the cost of leaving V1–V2 half-polished.
