#include "scheduler.h"
#include <algorithm>
#include <iostream>

scheduler::scheduler()
{
    time = 0;
}

void scheduler::addprocess(const process& p)
{
    processes.push_back(p);
}

void scheduler::runFCFS()
{
    time = 0;
    results.clear();

    if (processes.empty()){
        return;
    }

    // Reset process state and metrics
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

    // Sort processes by Arrival Time
    std::sort(
        processes.begin(),
        processes.end(),
        [](const process& a, const process& b)
        {
            return a.getArrival() < b.getArrival();
        }
    );

    int completed = 0;

    while (completed < static_cast<int>(processes.size()))
    {
        // Enqueue processes that have arrived at or before current CPU time
        for (size_t i = 0; i < processes.size(); i++)
        {
            if (processes[i].getArrival() <= time && processes[i].getState() == Process_State::NEW)
            {
                processes[i].setState(Process_State::READY);
                rqueue.addprocess(processes[i]);
            }
        }

        // If no process is ready in the queue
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

        // Dequeue next process to execute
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

void scheduler::reset()
{
    time = 0;
    results.clear();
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
