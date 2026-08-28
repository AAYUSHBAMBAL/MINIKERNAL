#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "../process/process.h"
#include "Ready_queue.h"
#include <iostream>
#include <vector>

using namespace std;

struct scheduleResult
{
    int pid;
    int starttime;
    int endtime;
};

struct contextSwitch
{
    int fromPid;
    int toPid;
    int time;
};

enum class SchedulingAlgorithm
{
    NONE,
    FCFS,
    SJF,
    SRTF,
    ROUND_ROBIN,
    PRIORITY
};

class scheduler
{
private:
    // All processes loaded into scheduler
    vector<process> processes;

    // Ready queue
    Ready_queue rqueue;

    // Current simulated scheduler time
    int time;

    // Completed execution segments
    vector<scheduleResult> results;

    // Context switches
    vector<contextSwitch> contextSwitches;

    // Previously running process
    int previousPid;

    // Currently running process (-1 for idle)
    int currentPid;

    // Algorithm being used for step-by-step simulation
    SchedulingAlgorithm currentAlgorithm;

    // Round Robin quantum
    int quantum;

    // Time spent in current quantum slice
    int currentSliceTime;

    // Index of current process
    int currentIndex;

    // Whether simulation has completed
    bool simulationFinished;

    // Record a context switch
    void recordContextSwitch(int newPid);

    // Private helpers for single-tick selection
    void checkArrivals();
    int selectNextProcessIndex();

public:
    scheduler();

    // Process management
    void addprocess(const process& p);
    void loadProcesses(const vector<process>& procs);
    void clearProcesses();

    // Complete batch scheduling simulations
    void runFCFS();
    void runSJF();
    void runSRTF();
    void runRoundRobin(int quantum);
    void runPriority();

    // Step-by-step simulation
    void startSimulation(SchedulingAlgorithm algorithm, int rrQuantum = 1);
    bool executeTick();
    bool isSimulationFinished() const;
    int getCurrentPid() const;
    SchedulingAlgorithm getCurrentAlgorithm() const;

    // Reset
    void reset();

    // Information
    int get_current_time() const;
    const vector<process>& getProcesses() const;
    const vector<scheduleResult>& getResults() const;
    bool isEmpty() const;
    bool hasPID(int pid) const;
    int size() const;

    // Context switch information
    const vector<contextSwitch>& getContextSwitches() const;
    int getContextSwitchCount() const;
};

#endif