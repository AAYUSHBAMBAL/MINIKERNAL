#include <iostream>
#include "process/process.h"
#include "scheduler/Ready_queue.h"

void printProcessState(Process_State state)
{
    switch (state)
    {
        case Process_State::NEW:        std::cout << "NEW"; break;
        case Process_State::READY:      std::cout << "READY"; break;
        case Process_State::RUNNING:    std::cout << "RUNNING"; break;
        case Process_State::WAITING:    std::cout << "WAITING"; break;
        case Process_State::TERMINATED: std::cout << "TERMINATED"; break;
    }
}

int main()
{
    std::cout << "=========================================\n";
    std::cout << "       MiniKernel - Ready Queue Test     \n";
    std::cout << "=========================================\n\n";

    // 1. Create sample processes
    process p1(1, 0, 5, 2); // PID=1, Arrival=0, Burst=5, Priority=2
    process p2(2, 1, 3, 1); // PID=2, Arrival=1, Burst=3, Priority=1
    process p3(3, 2, 8, 4); // PID=3, Arrival=2, Burst=8, Priority=4

    p1.setState(Process_State::READY);
    p2.setState(Process_State::READY);
    p3.setState(Process_State::READY);

    // 2. Instantiate Ready_queue
    Ready_queue q;

    std::cout << "--- Adding Processes to Ready Queue ---\n";
    std::cout << "Adding P1 (PID: 1, Burst: 5, Priority: 2)...\n";
    q.addprocess(p1);

    std::cout << "Adding P2 (PID: 2, Burst: 3, Priority: 1)...\n";
    q.addprocess(p2);

    std::cout << "Adding P3 (PID: 3, Burst: 8, Priority: 4)...\n";
    q.addprocess(p3);

    std::cout << "\n--- Displaying Ready Queue ---\n";
    q.display();

    std::cout << "\n--- Processing Queue (FIFO Execution) ---\n";
    while (!q.isEmpty())
    {
        process current = q.getNextProcess();
        current.setState(Process_State::RUNNING);

        std::cout << "Executing P" << current.getPid() 
                  << " | State: ";
        printProcessState(current.getState());
        std::cout << " | Burst Time: " << current.getBurst()
                  << " | Priority: " << current.getPriority() << "\n";

        q.display();
    }

    std::cout << "\n=========================================\n";
    std::cout << " Ready Queue testing completed cleanly!  \n";
    std::cout << "=========================================\n";

    return 0;
}