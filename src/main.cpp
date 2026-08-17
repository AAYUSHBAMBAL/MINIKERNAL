#include <iostream>
#include <iomanip>
#include "kernal/kernal.h"
#include "process/process.h"
#include "scheduler/scheduler.h"

void printHeader()
{
    std::cout << "=================================================================================\n";
    std::cout << "                        MiniKernel - FCFS CPU Scheduler                          \n";
    std::cout << "=================================================================================\n\n";
}

int main()
{
    printHeader();

    // Initialize Kernel module
    std::cout << "[+] Kernel Status: ";
    kernal();
    std::cout << "\n\n";

    // 1. Instantiate CPU Scheduler
    scheduler cpuScheduler;

    // 2. Add sample processes (PID, Arrival Time, Burst Time, Priority)
    std::cout << "[+] Loading Processes into Scheduler...\n";
    cpuScheduler.addprocess(process(1, 0, 5, 2)); // P1: Arrival=0, Burst=5
    cpuScheduler.addprocess(process(2, 1, 3, 1)); // P2: Arrival=1, Burst=3
    cpuScheduler.addprocess(process(3, 2, 8, 4)); // P3: Arrival=2, Burst=8
    cpuScheduler.addprocess(process(4, 3, 6, 3)); // P4: Arrival=3, Burst=6

    std::cout << "Total Processes Loaded: " << cpuScheduler.size() << "\n\n";

    // 3. Run FCFS Scheduling Algorithm
    std::cout << "[+] Executing First-Come, First-Served (FCFS) Scheduling...\n\n";
    cpuScheduler.runFCFS();

    // 4. Display Execution Results Table
    std::cout << "---------------------------------------------------------------------------------\n";
    std::cout << std::left 
              << std::setw(8)  << "PID"
              << std::setw(12) << "Arrival"
              << std::setw(10) << "Burst"
              << std::setw(10) << "Start"
              << std::setw(10) << "End"
              << std::setw(14) << "Turnaround"
              << std::setw(10) << "Waiting"
              << std::setw(10) << "Response" << "\n";
    std::cout << "---------------------------------------------------------------------------------\n";

    double totalWaiting = 0;
    double totalTurnaround = 0;

    for (const auto& proc : cpuScheduler.getProcesses())
    {
        totalWaiting += proc.getWaitingTime();
        totalTurnaround += proc.getTurnaroundTime();

        std::cout << std::left 
                  << std::setw(8)  << proc.getPid()
                  << std::setw(12) << proc.getArrival()
                  << std::setw(10) << proc.getBurst()
                  << std::setw(10) << proc.getStartTime()
                  << std::setw(10) << proc.getEndTime()
                  << std::setw(14) << proc.getTurnaroundTime()
                  << std::setw(10) << proc.getWaitingTime()
                  << std::setw(10) << proc.getResponseTime() << "\n";
    }
    std::cout << "---------------------------------------------------------------------------------\n";

    int numProcesses = cpuScheduler.size();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total Simulation Time : " << cpuScheduler.get_current_time() << " units\n";
    std::cout << "Average Waiting Time  : " << (totalWaiting / numProcesses) << " units\n";
    std::cout << "Average Turnaround    : " << (totalTurnaround / numProcesses) << " units\n";
    std::cout << "=================================================================================\n";

    return 0;
}