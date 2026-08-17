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

    if (processes.empty())
    {
        return;
    }

    // Reset process state to NEW
    for (auto& proc : processes)
    {
        proc.setState(Process_State::NEW);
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

int scheduler::size() const
{
    return static_cast<int>(processes.size());
}
