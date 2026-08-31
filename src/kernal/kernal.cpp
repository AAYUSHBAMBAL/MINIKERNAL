#include "kernal.h"
#include <iostream>

using namespace std;

kernal::kernal(int timerInterval)
    : timer(timerInterval), currentPid(-1)
{
}

process* kernal::createProcess(int arrival, int burst, int priority, int parent)
{
    return processManager.createProcess(arrival, burst, priority, parent);
}

process* kernal::createProcessWithPid(int pid, int arrival, int burst, int priority, int parent)
{
    return processManager.createProcessWithPid(pid, arrival, burst, priority, parent);
}

bool kernal::terminateProcess(int pid)
{
    if (currentPid == pid)
    {
        currentPid = -1;
    }
    memoryManager.deallocate(pid);
    return processManager.terminateProcess(pid);
}

bool kernal::removeProcess(int pid)
{
    if (currentPid == pid)
    {
        currentPid = -1;
    }
    memoryManager.deallocate(pid);
    return processManager.removeProcess(pid);
}

bool kernal::blockProcess(int pid)
{
    if (currentPid == pid)
    {
        currentPid = -1;
    }
    return processManager.blockProcess(pid);
}

bool kernal::unblockProcess(int pid)
{
    return processManager.unblockProcess(pid);
}

void kernal::tick()
{
    // Advance simulated CPU clock
    timer.tick();

    // Check if timer interrupt interval has expired
    if (timer.interruptTriggered())
    {
        handleTimerInterrupt();
        timer.resetInterrupt();
    }
}

void kernal::step(int ticks)
{
    if (ticks <= 0) ticks = 1;
    for (int i = 0; i < ticks; i++)
    {
        tick();
    }
}

void kernal::handleTimerInterrupt()
{
    cout << "[KERNEL] Timer interrupt at tick " << timer.getCurrentTick() << '\n';

    if (currentPid == -1)
    {
        cout << "[KERNEL] CPU is currently IDLE\n";
        return;
    }

    process* p = processManager.getProcess(currentPid);
    if (p)
    {
        cout << "[KERNEL] Running process: P" << currentPid 
             << " [Remaining=" << p->getRemainingTime() << "]\n";
    }
    else
    {
        cout << "[KERNEL] Running process: P" << currentPid << '\n';
    }
}

// -------------------------------------------------------------
// Unified Simulation Loop
// -------------------------------------------------------------

void kernal::startSimulation(SchedulingAlgorithm algorithm, int rrQuantum)
{
    sched.loadProcesses(processManager.getProcessList());
    if (algorithm == SchedulingAlgorithm::ROUND_ROBIN)
    {
        timer.setInterruptInterval(rrQuantum);
    }
    sched.startSimulation(algorithm, rrQuantum);
    currentPid = sched.getCurrentPid();
}

bool kernal::stepSimulation(int ticks)
{
    if (ticks <= 0) ticks = 1;

    for (int i = 0; i < ticks; i++)
    {
        if (sched.isSimulationFinished())
        {
            currentPid = -1;
            return false;
        }

        bool active = sched.executeTick();
        currentPid = sched.getCurrentPid();

        timer.tick();
        if (timer.interruptTriggered())
        {
            handleTimerInterrupt();
            timer.resetInterrupt();
        }

        if (!active)
        {
            currentPid = -1;
            return false;
        }
    }

    return !sched.isSimulationFinished();
}

void kernal::runSimulation(SchedulingAlgorithm algorithm, int rrQuantum)
{
    startSimulation(algorithm, rrQuantum);
    while (stepSimulation(1))
    {
        // Executes tick by tick until complete
    }
}

bool kernal::isSimulationFinished() const
{
    return sched.isSimulationFinished();
}

// -------------------------------------------------------------
// Batch Scheduling Delegation
// -------------------------------------------------------------

void kernal::runFCFS()
{
    sched.loadProcesses(processManager.getProcessList());
    sched.runFCFS();
}

void kernal::runSJF()
{
    sched.loadProcesses(processManager.getProcessList());
    sched.runSJF();
}

void kernal::runSRTF()
{
    sched.loadProcesses(processManager.getProcessList());
    sched.runSRTF();
}

void kernal::runRoundRobin(int quantum)
{
    sched.loadProcesses(processManager.getProcessList());
    sched.runRoundRobin(quantum);
}

void kernal::runPriority()
{
    sched.loadProcesses(processManager.getProcessList());
    sched.runPriority();
}

int kernal::getCurrentTime() const
{
    return timer.getCurrentTick();
}

int kernal::getCurrentPid() const
{
    return currentPid;
}

void kernal::setCurrentPid(int pid)
{
    currentPid = pid;
}

ProcessManager& kernal::getProcessManager()
{
    return processManager;
}

const ProcessManager& kernal::getProcessManager() const
{
    return processManager;
}

Timer& kernal::getTimer()
{
    return timer;
}

const Timer& kernal::getTimer() const
{
    return timer;
}

scheduler& kernal::getScheduler()
{
    return sched;
}

const scheduler& kernal::getScheduler() const
{
    return sched;
}

MemoryManager& kernal::getMemoryManager()
{
    return memoryManager;
}

const MemoryManager& kernal::getMemoryManager() const
{
    return memoryManager;
}

bool kernal::allocateMemory(int pid, int size, AllocationStrategy strategy)
{
    return memoryManager.allocate(pid, size, strategy);
}

bool kernal::deallocateMemory(int pid)
{
    return memoryManager.deallocate(pid);
}

VFS& kernal::getVFS()
{
    return vfs;
}

const VFS& kernal::getVFS() const
{
    return vfs;
}

void kernal::reset()
{
    processManager.clear();
    timer.reset();
    sched.clearProcesses();
    memoryManager.reset();
    vfs.reset();
    currentPid = -1;
}