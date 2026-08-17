#ifndef PROCESS_H
#define PROCESS_H

#include <ostream>

enum class Process_State
{
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
};

inline std::ostream& operator<<(std::ostream& os, Process_State state)
{
    switch (state)
    {
        case Process_State::NEW: return os << "NEW";
        case Process_State::READY: return os << "READY";
        case Process_State::RUNNING: return os << "RUNNING";
        case Process_State::WAITING: return os << "WAITING";
        case Process_State::TERMINATED: return os << "TERMINATED";
        default: return os << "UNKNOWN";
    }
}

class process
{
private:

    // Process ID
    int pid;

    // CPU information
    int Burst_time;
    int Remaining_time;

    // Scheduling information
    int Arrival_time;
    int priority;

    // Process state
    Process_State state;

    // Scheduling results
    int Start_time;
    int End_time;
    int Waiting_time;
    int Turnaround_time;
    int Response_time;

public:

    // Constructor
    process(int id, int arrival, int Burst, int priority = 0);

    // Getters

    int getPid() const
    {
        return pid;
    }

    int getArrival() const
    {
        return Arrival_time;
    }

    int getBurst() const
    {
        return Burst_time;
    }

    int getRemainingTime() const
    {
        return Remaining_time;
    }

    int getPriority() const
    {
        return priority;
    }

    Process_State getState() const
    {
        return state;
    }

    int getStartTime() const
    {
        return Start_time;
    }

    int getEndTime() const
    {
        return End_time;
    }

    int getWaitingTime() const
    {
        return Waiting_time;
    }

    int getTurnaroundTime() const
    {
        return Turnaround_time;
    }

    int getResponseTime() const
    {
        return Response_time;
    }


    // Setters

    void setPid(int id)
    {
        pid = id;
    }

    void setArrival(int arrival)
    {
        Arrival_time = arrival;
    }

    void setBurst(int Burst)
    {
        Burst_time = Burst;
    }

    void setRemainingTime(int newTime)
    {
        Remaining_time = newTime;
    }

    void setPriority(int newPriority)
    {
        priority = newPriority;
    }

    void setState(Process_State newState)
    {
        state = newState;
    }

    void setStartTime(int start)
    {
        Start_time = start;
    }

    void setEndTime(int end)
    {
        End_time = end;
    }

    void setWaitingTime(int waiting)
    {
        Waiting_time = waiting;
    }

    void setTurnaroundTime(int turnaround)
    {
        Turnaround_time = turnaround;
    }

    void setResponseTime(int response)
    {
        Response_time = response;
    }
};

#endif
