#ifndef KERNAL_H
#define KERNAL_H

#include <vector>
#include "../process/process_manager.h"
#include "../scheduler/scheduler.h"
#include "../timer/timer.h"
#include "../memory/memory_manager.h"
#include "../vfs/vfs.h"

class kernal
{
private:
    // Manages all processes in the system
    ProcessManager processManager;

    // Simulated CPU hardware timer
    Timer timer;

    // CPU scheduler
    scheduler sched;

    // Physical Memory Manager
    MemoryManager memoryManager;

    // Virtual File System
    VFS vfs;

    // PID of the process currently using the CPU (-1 for idle)
    int currentPid;

    // Handle a timer interrupt
    void handleTimerInterrupt();

public:
    // Constructor
    kernal(int timerInterval = 1);

    // Process creation
    process* createProcess(int arrival, int burst, int priority = 0, int parent = 0);
    process* createProcessWithPid(int pid, int arrival, int burst, int priority = 0, int parent = 0);

    // Process termination and removal
    bool terminateProcess(int pid);
    bool removeProcess(int pid);
    bool blockProcess(int pid);
    bool unblockProcess(int pid);

    // Clock and simulation
    void tick();
    void step(int ticks = 1);

    // Unified Simulation Loop
    void startSimulation(SchedulingAlgorithm algorithm, int rrQuantum = 1);
    bool stepSimulation(int ticks = 1);
    void runSimulation(SchedulingAlgorithm algorithm, int rrQuantum = 1);
    bool isSimulationFinished() const;

    // Batch scheduling delegation
    void runFCFS();
    void runSJF();
    void runSRTF();
    void runRoundRobin(int quantum);
    void runPriority();

    // Getters and Accessors
    int getCurrentTime() const;
    int getCurrentPid() const;
    void setCurrentPid(int pid);

    ProcessManager& getProcessManager();
    const ProcessManager& getProcessManager() const;

    Timer& getTimer();
    const Timer& getTimer() const;

    scheduler& getScheduler();
    const scheduler& getScheduler() const;

    MemoryManager& getMemoryManager();
    const MemoryManager& getMemoryManager() const;

    VFS& getVFS();
    const VFS& getVFS() const;

    bool allocateMemory(int pid, int size, AllocationStrategy strategy = AllocationStrategy::FIRST_FIT);
    bool deallocateMemory(int pid);

    // Reset the entire Kernel state
    void reset();
};

#endif