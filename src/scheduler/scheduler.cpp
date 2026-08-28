#include "scheduler.h"
#include <algorithm>
#include <iostream>

scheduler::scheduler()
{
    time = 0;
    previousPid = -1;
    currentPid = -1;
    currentAlgorithm = SchedulingAlgorithm::NONE;
    quantum = 1;
    currentSliceTime = 0;
    currentIndex = -1;
    simulationFinished = true;
}

void scheduler::addprocess(const process& p)
{
    processes.push_back(p);
}

void scheduler::loadProcesses(const vector<process>& procs)
{
    processes = procs;
}

void scheduler::clearProcesses()
{
    processes.clear();
    results.clear();
    contextSwitches.clear();
    time = 0;
    previousPid = -1;
    currentPid = -1;
    currentAlgorithm = SchedulingAlgorithm::NONE;
    quantum = 1;
    currentSliceTime = 0;
    currentIndex = -1;
    simulationFinished = true;
    rqueue = Ready_queue();
}

void scheduler::recordContextSwitch(int newPid)
{
    // If there was no previous process running, this is initial CPU dispatch (not a context switch)
    if (previousPid == -1)
    {
        previousPid = newPid;
        return;
    }

    // If same process continues running, no context switch occurred
    if (previousPid == newPid)
    {
        return;
    }

    // Different process is running now -> context switch occurred
    contextSwitch cs;
    cs.fromPid = previousPid;
    cs.toPid = newPid;
    cs.time = time;
    contextSwitches.push_back(cs);

    previousPid = newPid;
}

// -------------------------------------------------------------
// Batch Simulation Methods
// -------------------------------------------------------------

void scheduler::runFCFS()
{
    time = 0;
    results.clear();
    contextSwitches.clear();
    previousPid = -1;
    currentPid = -1;
    rqueue = Ready_queue();

    if (processes.empty())
    {
        return;
    }

    for (auto& proc : processes)
    {
        proc.setState(Process_State::NEW);
        proc.setRemainingTime(proc.getBurst());
        proc.setStartTime(-1);
        proc.setEndTime(-1);
        proc.setWaitingTime(0);
        proc.setTurnaroundTime(0);
        proc.setResponseTime(-1);
    }

    std::sort(
        processes.begin(),
        processes.end(),
        [](const process& a, const process& b)
        {
            if (a.getArrival() != b.getArrival())
                return a.getArrival() < b.getArrival();
            return a.getPid() < b.getPid();
        }
    );

    int completed = 0;

    while (completed < static_cast<int>(processes.size()))
    {
        for (size_t i = 0; i < processes.size(); i++)
        {
            if (processes[i].getArrival() <= time && processes[i].getState() == Process_State::NEW)
            {
                processes[i].setState(Process_State::READY);
                rqueue.addprocess(processes[i]);
            }
        }

        if (rqueue.isEmpty())
        {
            int next_arrival = -1;
            for (const auto& proc : processes)
            {
                if (proc.getState() == Process_State::NEW)
                {
                    if (next_arrival == -1 || proc.getArrival() < next_arrival)
                    {
                        next_arrival = proc.getArrival();
                    }
                }
            }

            if (next_arrival != -1 && next_arrival > time)
            {
                time = next_arrival;
            }
            else
            {
                time++;
            }
            continue;
        }

        process current = rqueue.getNextProcess();

        int index = -1;
        for (size_t i = 0; i < processes.size(); i++)
        {
            if (processes[i].getPid() == current.getPid())
            {
                index = static_cast<int>(i);
                break;
            }
        }

        if (index == -1)
        {
            continue;
        }

        recordContextSwitch(processes[index].getPid());

        processes[index].setState(Process_State::RUNNING);

        int starttime = time;
        processes[index].setStartTime(starttime);
        processes[index].setResponseTime(starttime - processes[index].getArrival());

        time += processes[index].getBurst();
        int endtime = time;

        processes[index].setEndTime(endtime);
        int turnaround = endtime - processes[index].getArrival();
        int waiting_time = turnaround - processes[index].getBurst();

        processes[index].setWaitingTime(waiting_time);
        processes[index].setTurnaroundTime(turnaround);
        processes[index].setRemainingTime(0);
        processes[index].setState(Process_State::TERMINATED);

        scheduleResult result;
        result.pid = processes[index].getPid();
        result.starttime = starttime;
        result.endtime = endtime;

        results.push_back(result);
        completed++;
    }
}

void scheduler::runSJF()
{
    time = 0;
    results.clear();
    contextSwitches.clear();
    previousPid = -1;
    currentPid = -1;
    rqueue = Ready_queue();

    if (processes.empty())
    {
        return;
    }

    for (auto& proc : processes)
    {
        proc.setState(Process_State::NEW);
        proc.setRemainingTime(proc.getBurst());
        proc.setStartTime(-1);
        proc.setEndTime(-1);
        proc.setWaitingTime(0);
        proc.setTurnaroundTime(0);
        proc.setResponseTime(-1);
    }

    int completed = 0;
    int total_processes = static_cast<int>(processes.size());

    while (completed < total_processes)
    {
        int selected_index = -1;

        for (int i = 0; i < total_processes; i++)
        {
            if (processes[i].getState() == Process_State::NEW && processes[i].getArrival() <= time)
            {
                if (selected_index == -1)
                {
                    selected_index = i;
                }
                else if (processes[i].getBurst() < processes[selected_index].getBurst())
                {
                    selected_index = i;
                }
                else if (processes[i].getBurst() == processes[selected_index].getBurst() &&
                         processes[i].getArrival() < processes[selected_index].getArrival())
                {
                    selected_index = i;
                }
                else if (processes[i].getBurst() == processes[selected_index].getBurst() &&
                         processes[i].getArrival() == processes[selected_index].getArrival() &&
                         processes[i].getPid() < processes[selected_index].getPid())
                {
                    selected_index = i;
                }
            }
        }

        if (selected_index == -1)
        {
            int next_arrival = -1;
            for (int i = 0; i < total_processes; i++)
            {
                if (processes[i].getState() == Process_State::NEW)
                {
                    if (next_arrival == -1 || processes[i].getArrival() < next_arrival)
                    {
                        next_arrival = processes[i].getArrival();
                    }
                }
            }

            if (next_arrival != -1 && next_arrival > time)
            {
                time = next_arrival;
            }
            else
            {
                time++;
            }
            continue;
        }

        processes[selected_index].setState(Process_State::READY);
        recordContextSwitch(processes[selected_index].getPid());
        processes[selected_index].setState(Process_State::RUNNING);

        int starttime = time;
        processes[selected_index].setStartTime(starttime);
        processes[selected_index].setResponseTime(starttime - processes[selected_index].getArrival());

        time += processes[selected_index].getBurst();
        int endtime = time;

        processes[selected_index].setEndTime(endtime);

        int turnaround = endtime - processes[selected_index].getArrival();
        int waiting = turnaround - processes[selected_index].getBurst();

        processes[selected_index].setTurnaroundTime(turnaround);
        processes[selected_index].setWaitingTime(waiting);
        processes[selected_index].setRemainingTime(0);
        processes[selected_index].setState(Process_State::TERMINATED);

        scheduleResult result;
        result.pid = processes[selected_index].getPid();
        result.starttime = starttime;
        result.endtime = endtime;

        results.push_back(result);
        completed++;
    }
}

void scheduler::runSRTF()
{
    time = 0;
    results.clear();
    contextSwitches.clear();
    previousPid = -1;
    currentPid = -1;
    rqueue = Ready_queue();

    if (processes.empty())
    {
        return;
    }

    for (auto& proc : processes)
    {
        proc.setState(Process_State::NEW);
        proc.setRemainingTime(proc.getBurst());
        proc.setStartTime(-1);
        proc.setEndTime(-1);
        proc.setWaitingTime(0);
        proc.setTurnaroundTime(0);
        proc.setResponseTime(-1);
    }

    int completed = 0;
    int total_processes = static_cast<int>(processes.size());

    while (completed < total_processes)
    {
        int selected_index = -1;

        for (int i = 0; i < total_processes; i++)
        {
            if (processes[i].getState() != Process_State::TERMINATED &&
                processes[i].getArrival() <= time &&
                processes[i].getRemainingTime() > 0)
            {
                if (selected_index == -1)
                {
                    selected_index = i;
                }
                else if (processes[i].getRemainingTime() < processes[selected_index].getRemainingTime())
                {
                    selected_index = i;
                }
                else if (processes[i].getRemainingTime() == processes[selected_index].getRemainingTime())
                {
                    if (processes[i].getArrival() < processes[selected_index].getArrival())
                    {
                        selected_index = i;
                    }
                    else if (processes[i].getArrival() == processes[selected_index].getArrival() &&
                             processes[i].getPid() < processes[selected_index].getPid())
                    {
                        selected_index = i;
                    }
                }
            }
        }

        if (selected_index == -1)
        {
            int next_arrival = -1;
            for (int i = 0; i < total_processes; i++)
            {
                if (processes[i].getState() != Process_State::TERMINATED && processes[i].getRemainingTime() > 0)
                {
                    if (next_arrival == -1 || processes[i].getArrival() < next_arrival)
                    {
                        next_arrival = processes[i].getArrival();
                    }
                }
            }

            if (next_arrival != -1 && next_arrival > time)
            {
                time = next_arrival;
            }
            else
            {
                time++;
            }
            continue;
        }

        process& current = processes[selected_index];

        if (current.getStartTime() == -1)
        {
            current.setStartTime(time);
            current.setResponseTime(time - current.getArrival());
        }

        recordContextSwitch(current.getPid());
        current.setState(Process_State::RUNNING);
        int segmentStart = time;

        current.setRemainingTime(current.getRemainingTime() - 1);
        time++;

        if (current.getRemainingTime() == 0)
        {
            current.setEndTime(time);
            int turnaround = time - current.getArrival();
            int waiting = turnaround - current.getBurst();

            current.setTurnaroundTime(turnaround);
            current.setWaitingTime(waiting);
            current.setState(Process_State::TERMINATED);

            completed++;
        }
        else
        {
            current.setState(Process_State::READY);
        }

        if (!results.empty() && results.back().pid == current.getPid() && results.back().endtime == segmentStart)
        {
            results.back().endtime = time;
        }
        else
        {
            scheduleResult segment;
            segment.pid = current.getPid();
            segment.starttime = segmentStart;
            segment.endtime = time;
            results.push_back(segment);
        }
    }
}

void scheduler::runRoundRobin(int quantum)
{
    time = 0;
    results.clear();
    contextSwitches.clear();
    previousPid = -1;
    currentPid = -1;
    rqueue = Ready_queue();

    if (processes.empty() || quantum <= 0)
    {
        return;
    }

    for (auto& p : processes)
    {
        p.setState(Process_State::NEW);
        p.setRemainingTime(p.getBurst());
        p.setStartTime(-1);
        p.setEndTime(-1);
        p.setWaitingTime(0);
        p.setTurnaroundTime(0);
        p.setResponseTime(-1);
    }

    int completed = 0;
    int total_processes = static_cast<int>(processes.size());

    auto check_and_enqueue_arrivals = [&](int current_time) {
        for (int i = 0; i < total_processes; i++)
        {
            if (processes[i].getState() == Process_State::NEW && processes[i].getArrival() <= current_time)
            {
                processes[i].setState(Process_State::READY);
                rqueue.addprocess(processes[i]);
            }
        }
    };

    check_and_enqueue_arrivals(time);

    while (completed < total_processes)
    {
        if (rqueue.isEmpty())
        {
            int next_arrival = -1;
            for (int i = 0; i < total_processes; i++)
            {
                if (processes[i].getState() == Process_State::NEW)
                {
                    if (next_arrival == -1 || processes[i].getArrival() < next_arrival)
                    {
                        next_arrival = processes[i].getArrival();
                    }
                }
            }

            if (next_arrival != -1 && next_arrival > time)
            {
                time = next_arrival;
            }
            else
            {
                time++;
            }
            check_and_enqueue_arrivals(time);
            continue;
        }

        process current = rqueue.getNextProcess();
        int currentIndex = -1;

        for (int i = 0; i < total_processes; i++)
        {
            if (processes[i].getPid() == current.getPid())
            {
                currentIndex = i;
                break;
            }
        }

        if (currentIndex == -1)
        {
            continue;
        }

        process& running = processes[currentIndex];

        if (running.getStartTime() == -1)
        {
            running.setStartTime(time);
            running.setResponseTime(time - running.getArrival());
        }

        recordContextSwitch(running.getPid());
        running.setState(Process_State::RUNNING);
        int segmentStart = time;

        int executionTime = std::min(quantum, running.getRemainingTime());
        running.setRemainingTime(running.getRemainingTime() - executionTime);
        time += executionTime;

        check_and_enqueue_arrivals(time);

        if (!results.empty() && results.back().pid == running.getPid() && results.back().endtime == segmentStart)
        {
            results.back().endtime = time;
        }
        else
        {
            scheduleResult segment;
            segment.pid = running.getPid();
            segment.starttime = segmentStart;
            segment.endtime = time;
            results.push_back(segment);
        }

        if (running.getRemainingTime() == 0)
        {
            running.setEndTime(time);
            int turnaround = time - running.getArrival();
            int waiting = turnaround - running.getBurst();

            running.setTurnaroundTime(turnaround);
            running.setWaitingTime(waiting);
            running.setState(Process_State::TERMINATED);

            completed++;
        }
        else
        {
            running.setState(Process_State::READY);
            rqueue.addprocess(running);
        }
    }
}

void scheduler::runPriority()
{
    time = 0;
    results.clear();
    contextSwitches.clear();
    previousPid = -1;
    currentPid = -1;
    rqueue = Ready_queue();

    if (processes.empty())
    {
        return;
    }

    for (auto& p : processes)
    {
        p.setState(Process_State::NEW);
        p.setRemainingTime(p.getBurst());
        p.setStartTime(-1);
        p.setEndTime(-1);
        p.setWaitingTime(0);
        p.setTurnaroundTime(0);
        p.setResponseTime(-1);
    }

    int completed = 0;
    int total_processes = static_cast<int>(processes.size());

    while (completed < total_processes)
    {
        int selected_index = -1;

        for (int i = 0; i < total_processes; i++)
        {
            if (processes[i].getState() != Process_State::TERMINATED && processes[i].getArrival() <= time)
            {
                if (selected_index == -1)
                {
                    selected_index = i;
                }
                else if (processes[i].getPriority() < processes[selected_index].getPriority())
                {
                    selected_index = i;
                }
                else if (processes[i].getPriority() == processes[selected_index].getPriority())
                {
                    if (processes[i].getArrival() < processes[selected_index].getArrival())
                    {
                        selected_index = i;
                    }
                    else if (processes[i].getArrival() == processes[selected_index].getArrival() &&
                             processes[i].getPid() < processes[selected_index].getPid())
                    {
                        selected_index = i;
                    }
                }
            }
        }

        if (selected_index == -1)
        {
            int next_arrival = -1;
            for (int i = 0; i < total_processes; i++)
            {
                if (processes[i].getState() != Process_State::TERMINATED)
                {
                    if (next_arrival == -1 || processes[i].getArrival() < next_arrival)
                    {
                        next_arrival = processes[i].getArrival();
                    }
                }
            }

            if (next_arrival != -1 && next_arrival > time)
            {
                time = next_arrival;
            }
            else
            {
                time++;
            }
            continue;
        }

        process& current = processes[selected_index];

        if (current.getStartTime() == -1)
        {
            current.setStartTime(time);
            current.setResponseTime(time - current.getArrival());
        }

        recordContextSwitch(current.getPid());
        current.setState(Process_State::RUNNING);

        int startTime = time;
        time += current.getBurst();
        int endTime = time;

        current.setEndTime(endTime);
        int turnaround = endTime - current.getArrival();
        int waiting = turnaround - current.getBurst();

        current.setTurnaroundTime(turnaround);
        current.setWaitingTime(waiting);
        current.setRemainingTime(0);
        current.setState(Process_State::TERMINATED);

        scheduleResult segment;
        segment.pid = current.getPid();
        segment.starttime = startTime;
        segment.endtime = endTime;

        results.push_back(segment);
        completed++;
    }
}

// -------------------------------------------------------------
// Step-by-Step Single-Tick Simulation
// -------------------------------------------------------------

void scheduler::startSimulation(SchedulingAlgorithm algorithm, int rrQuantum)
{
    time = 0;
    results.clear();
    contextSwitches.clear();
    previousPid = -1;
    currentPid = -1;
    currentAlgorithm = algorithm;
    quantum = (rrQuantum <= 0) ? 1 : rrQuantum;
    currentSliceTime = 0;
    currentIndex = -1;
    simulationFinished = processes.empty();
    rqueue = Ready_queue();

    for (auto& proc : processes)
    {
        proc.setState(Process_State::NEW);
        proc.setRemainingTime(proc.getBurst());
        proc.setStartTime(-1);
        proc.setEndTime(-1);
        proc.setWaitingTime(0);
        proc.setTurnaroundTime(0);
        proc.setResponseTime(-1);
    }
}

void scheduler::checkArrivals()
{
    for (size_t i = 0; i < processes.size(); i++)
    {
        if (processes[i].getState() == Process_State::NEW && processes[i].getArrival() <= time)
        {
            processes[i].setState(Process_State::READY);
            if (currentAlgorithm == SchedulingAlgorithm::FCFS || currentAlgorithm == SchedulingAlgorithm::ROUND_ROBIN)
            {
                rqueue.addprocess(processes[i]);
            }
        }
    }
}

int scheduler::selectNextProcessIndex()
{
    int total = static_cast<int>(processes.size());

    // 1. FCFS (Non-preemptive queue)
    if (currentAlgorithm == SchedulingAlgorithm::FCFS)
    {
        if (currentIndex != -1 && processes[currentIndex].getRemainingTime() > 0)
        {
            return currentIndex;
        }
        if (!rqueue.isEmpty())
        {
            process nextProc = rqueue.getNextProcess();
            for (int i = 0; i < total; i++)
            {
                if (processes[i].getPid() == nextProc.getPid())
                {
                    return i;
                }
            }
        }
        return -1;
    }

    // 2. SJF (Non-preemptive Shortest Job)
    if (currentAlgorithm == SchedulingAlgorithm::SJF)
    {
        if (currentIndex != -1 && processes[currentIndex].getRemainingTime() > 0)
        {
            return currentIndex;
        }
        int best = -1;
        for (int i = 0; i < total; i++)
        {
            if (processes[i].getState() == Process_State::READY && processes[i].getRemainingTime() > 0)
            {
                if (best == -1 || processes[i].getBurst() < processes[best].getBurst() ||
                    (processes[i].getBurst() == processes[best].getBurst() && processes[i].getArrival() < processes[best].getArrival()) ||
                    (processes[i].getBurst() == processes[best].getBurst() && processes[i].getArrival() == processes[best].getArrival() && processes[i].getPid() < processes[best].getPid()))
                {
                    best = i;
                }
            }
        }
        return best;
    }

    // 3. SRTF (Preemptive Shortest Remaining Time)
    if (currentAlgorithm == SchedulingAlgorithm::SRTF)
    {
        int best = -1;
        for (int i = 0; i < total; i++)
        {
            if ((processes[i].getState() == Process_State::READY || processes[i].getState() == Process_State::RUNNING) &&
                processes[i].getRemainingTime() > 0 && processes[i].getArrival() <= time)
            {
                if (best == -1 || processes[i].getRemainingTime() < processes[best].getRemainingTime() ||
                    (processes[i].getRemainingTime() == processes[best].getRemainingTime() && processes[i].getArrival() < processes[best].getArrival()) ||
                    (processes[i].getRemainingTime() == processes[best].getRemainingTime() && processes[i].getArrival() == processes[best].getArrival() && processes[i].getPid() < processes[best].getPid()))
                {
                    best = i;
                }
            }
        }
        return best;
    }

    // 4. Round Robin (Quantum-based)
    if (currentAlgorithm == SchedulingAlgorithm::ROUND_ROBIN)
    {
        if (currentIndex != -1 && currentSliceTime < quantum && processes[currentIndex].getRemainingTime() > 0)
        {
            return currentIndex;
        }

        // Quantum expired while process still has remaining work
        if (currentIndex != -1 && processes[currentIndex].getRemainingTime() > 0)
        {
            processes[currentIndex].setState(Process_State::READY);
            rqueue.addprocess(processes[currentIndex]);
            currentIndex = -1;
            currentSliceTime = 0;
        }

        if (!rqueue.isEmpty())
        {
            process nextProc = rqueue.getNextProcess();
            for (int i = 0; i < total; i++)
            {
                if (processes[i].getPid() == nextProc.getPid())
                {
                    currentSliceTime = 0;
                    return i;
                }
            }
        }
        return -1;
    }

    // 5. Priority (Non-preemptive)
    if (currentAlgorithm == SchedulingAlgorithm::PRIORITY)
    {
        if (currentIndex != -1 && processes[currentIndex].getRemainingTime() > 0)
        {
            return currentIndex;
        }
        int best = -1;
        for (int i = 0; i < total; i++)
        {
            if (processes[i].getState() == Process_State::READY && processes[i].getRemainingTime() > 0)
            {
                if (best == -1 || processes[i].getPriority() < processes[best].getPriority() ||
                    (processes[i].getPriority() == processes[best].getPriority() && processes[i].getArrival() < processes[best].getArrival()) ||
                    (processes[i].getPriority() == processes[best].getPriority() && processes[i].getArrival() == processes[best].getArrival() && processes[i].getPid() < processes[best].getPid()))
                {
                    best = i;
                }
            }
        }
        return best;
    }

    return -1;
}

bool scheduler::executeTick()
{
    if (simulationFinished || processes.empty())
    {
        simulationFinished = true;
        return false;
    }

    // Check for new arrivals at current tick
    checkArrivals();

    // Select process to execute
    int selected = selectNextProcessIndex();

    // Case 1: CPU is IDLE
    if (selected == -1)
    {
        currentPid = -1;
        currentIndex = -1;
        previousPid = -1;

        // Check if all processes are finished
        bool allDone = true;
        for (const auto& proc : processes)
        {
            if (proc.getState() != Process_State::TERMINATED)
            {
                allDone = false;
                break;
            }
        }

        if (allDone)
        {
            simulationFinished = true;
            return false;
        }

        time++;
        return true;
    }

    // Case 2: Process is running
    currentIndex = selected;
    process& current = processes[currentIndex];

    if (current.getStartTime() == -1)
    {
        current.setStartTime(time);
        current.setResponseTime(time - current.getArrival());
    }

    recordContextSwitch(current.getPid());
    current.setState(Process_State::RUNNING);
    currentPid = current.getPid();

    int segmentStart = time;
    current.setRemainingTime(current.getRemainingTime() - 1);
    currentSliceTime++;
    time++;

    // Update Gantt segments
    if (!results.empty() && results.back().pid == current.getPid() && results.back().endtime == segmentStart)
    {
        results.back().endtime = time;
    }
    else
    {
        scheduleResult seg;
        seg.pid = current.getPid();
        seg.starttime = segmentStart;
        seg.endtime = time;
        results.push_back(seg);
    }

    // Check if process finished on this tick
    if (current.getRemainingTime() == 0)
    {
        current.setEndTime(time);
        int turnaround = time - current.getArrival();
        int waiting = turnaround - current.getBurst();

        current.setTurnaroundTime(turnaround);
        current.setWaitingTime(waiting);
        current.setState(Process_State::TERMINATED);

        currentIndex = -1;
        currentSliceTime = 0;
        currentPid = -1;
    }

    // Enqueue arrivals that arrived at the newly reached time
    checkArrivals();

    // Check if all processes have completed
    bool allCompleted = true;
    for (const auto& proc : processes)
    {
        if (proc.getState() != Process_State::TERMINATED)
        {
            allCompleted = false;
            break;
        }
    }

    if (allCompleted)
    {
        simulationFinished = true;
    }

    return true;
}

bool scheduler::isSimulationFinished() const
{
    return simulationFinished;
}

int scheduler::getCurrentPid() const
{
    return currentPid;
}

SchedulingAlgorithm scheduler::getCurrentAlgorithm() const
{
    return currentAlgorithm;
}

void scheduler::reset()
{
    time = 0;
    results.clear();
    contextSwitches.clear();
    previousPid = -1;
    currentPid = -1;
    currentAlgorithm = SchedulingAlgorithm::NONE;
    quantum = 1;
    currentSliceTime = 0;
    currentIndex = -1;
    simulationFinished = true;
    rqueue = Ready_queue();

    for (size_t i = 0; i < processes.size(); i++)
    {
        processes[i].setState(Process_State::NEW);
        processes[i].setRemainingTime(processes[i].getBurst());
        processes[i].setStartTime(-1);
        processes[i].setEndTime(-1);
        processes[i].setWaitingTime(0);
        processes[i].setTurnaroundTime(0);
        processes[i].setResponseTime(-1);
    }
}

int scheduler::get_current_time() const
{
    return time;
}

const std::vector<process>& scheduler::getProcesses() const
{
    return processes;
}

const std::vector<scheduleResult>& scheduler::getResults() const
{
    return results;
}

const std::vector<contextSwitch>& scheduler::getContextSwitches() const
{
    return contextSwitches;
}

int scheduler::getContextSwitchCount() const
{
    return static_cast<int>(contextSwitches.size());
}

bool scheduler::isEmpty() const
{
    return processes.empty();
}

bool scheduler::hasPID(int pid) const
{
    for (const auto& proc : processes)
    {
        if (proc.getPid() == pid)
        {
            return true;
        }
    }
    return false;
}

int scheduler::size() const
{
    return static_cast<int>(processes.size());
}
