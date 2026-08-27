#include "shell.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>

using namespace std;

void Shell::start() {
    string command;

    cout << "\n";
    cout << "========================================\n";
    cout << "          MiniKERNAL V1 Shell           \n";
    cout << "========================================\n";
    cout << "Type 'help' to see available commands.\n\n";

    while (true) {
        cout << "MiniKERNAL>> ";
        if (!getline(cin, command)) {
            break;
        }

        size_t first = command.find_first_not_of(" \t\r\n");
        if (first == string::npos) continue;
        size_t last = command.find_last_not_of(" \t\r\n");
        command = command.substr(first, (last - first + 1));

        if (command == "exit") {
            cout << "Shutting down MiniKERNAL...\n";
            break;
        }

        execute_command(command);
    }
}

void Shell::execute_command(const string& command) {
    if (command == "create") {
        create_process();
    }
    else if (command == "list") {
        list_processes();
    }
    else if (command == "FCFS" || command == "fcfs") {
        runFCFS();
    }
    else if (command == "SJF" || command == "sjf") {
        runSJF();
    }
    else if (command == "SRTF" || command == "srtf") {
        runSRTF();
    }
    else if (command == "RR" || command == "rr") {
        runRoundRobin();
    }
    else if (command == "Priority" || command == "priority") {
        runPriority();
    }
    else if (command == "result") {
        result();
    }
    else if (command == "gantt") {
        show_gantt();
    }
    else if (command == "clear") {
        clear_screen();
    }
    else if (command == "help") {
        help();
    }
    else if (command == "reset") {
        sched.reset();
        cout << "\nScheduler reset to initial state.\n\n";
    }
    else {
        cout << "Unknown command: " << command << "\n";
        cout << "Type 'help' to see available commands.\n\n";
    }
}

void Shell::create_process() {
    int pid, arrival, burst, priority;

    cout << "Enter the PID: ";
    if (!(cin >> pid)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for PID.\n\n"; return; }
    if (pid < 0) {
        cin.ignore(1000, '\n');
        cout << "[Error] PID cannot be negative.\n\n";
        return;
    }
    if (sched.hasPID(pid)) {
        cin.ignore(1000, '\n');
        cout << "[Error] Process with PID " << pid << " already exists.\n\n";
        return;
    }

    cout << "Enter the Arrival time: ";
    if (!(cin >> arrival)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for Arrival time.\n\n"; return; }
    if (arrival < 0) {
        cin.ignore(1000, '\n');
        cout << "[Error] Arrival time cannot be negative.\n\n";
        return;
    }

    cout << "Enter the Burst time: ";
    if (!(cin >> burst)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for Burst time.\n\n"; return; }
    if (burst <= 0) {
        cin.ignore(1000, '\n');
        cout << "[Error] Burst time must be greater than 0.\n\n";
        return;
    }

    cout << "Enter the Priority: ";
    if (!(cin >> priority)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for Priority.\n\n"; return; }
    cin.ignore(1000, '\n');

    process p(pid, arrival, burst, priority);
    sched.addprocess(p);
    cout << "\nProcess created successfully.\n\n";
}

void Shell::list_processes() {
    const auto& processes = sched.getProcesses();

    if (processes.empty()) {
        cout << "\nNo processes available.\n\n";
        return;
    }

    cout << "\n";
    cout << "------------------------------------------------------------\n";
    cout << left
              << setw(8)  << "PID"
              << setw(12) << "Arrival"
              << setw(10) << "Burst"
              << setw(10) << "Priority"
              << "State\n";
    cout << "------------------------------------------------------------\n";

    for (const auto& p : processes) {
        cout << left
                  << setw(8)  << p.getPid()
                  << setw(12) << p.getArrival()
                  << setw(10) << p.getBurst()
                  << setw(10) << p.getPriority();

        switch (p.getState()) {
            case Process_State::NEW:        cout << "NEW"; break;
            case Process_State::READY:      cout << "READY"; break;
            case Process_State::RUNNING:    cout << "RUNNING"; break;
            case Process_State::WAITING:    cout << "WAITING"; break;
            case Process_State::TERMINATED: cout << "TERMINATED"; break;
        }
        cout << '\n';
    }
    cout << "------------------------------------------------------------\n\n";
}

void Shell::runFCFS() {
    if (sched.isEmpty()) {
        cout << "\nNo processes available to schedule.\n";
        cout << "Create processes first.\n\n";
        return;
    }

    cout << "\n[+] Executing FCFS Scheduling...\n\n";
    sched.runFCFS();

    cout << "FCFS scheduling completed.\n";
    cout << "Total Simulation Time: " << sched.get_current_time() << " units\n\n";

    show_gantt();
}

void Shell::runSJF() {
    if (sched.isEmpty()) {
        cout << "\nNo processes available to schedule.\n";
        cout << "Create processes first.\n\n";
        return;
    }

    cout << "\n[+] Executing Shortest Job First (SJF) Scheduling...\n\n";
    sched.runSJF();

    cout << "SJF scheduling completed.\n";
    cout << "Total Simulation Time: " << sched.get_current_time() << " units\n\n";

    show_gantt();
}

void Shell::runSRTF() {
    if (sched.isEmpty()) {
        cout << "\nNo processes available to schedule.\n";
        cout << "Create processes first.\n\n";
        return;
    }

    cout << "\n[+] Executing Shortest Remaining Time First (SRTF) Scheduling...\n\n";
    sched.runSRTF();

    cout << "SRTF scheduling completed.\n";
    cout << "Total Simulation Time: " << sched.get_current_time() << " units\n\n";

    show_gantt();
}

void Shell::runRoundRobin() {
    if (sched.isEmpty()) {
        cout << "\nNo processes available to schedule.\n";
        cout << "Create processes first.\n\n";
        return;
    }

    int quantum;
    cout << "Enter Time Quantum: ";
    if (!(cin >> quantum)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[Error] Invalid input for time quantum.\n\n";
        return;
    }
    cin.ignore(1000, '\n');

    if (quantum <= 0) {
        cout << "[Error] Time quantum must be greater than 0.\n\n";
        return;
    }

    cout << "\n[+] Executing Round Robin (RR) Scheduling (Quantum = " << quantum << ")...\n\n";
    sched.runRoundRobin(quantum);

    cout << "Round Robin scheduling completed.\n";
    cout << "Total Simulation Time: " << sched.get_current_time() << " units\n\n";

    show_gantt();
}

void Shell::runPriority() {
    if (sched.isEmpty()) {
        cout << "\nNo processes available to schedule.\n";
        cout << "Create processes first.\n\n";
        return;
    }

    cout << "\n[+] Executing Priority Scheduling...\n\n";
    sched.runPriority();

    cout << "Priority scheduling completed.\n";
    cout << "Total Simulation Time: " << sched.get_current_time() << " units\n\n";

    show_gantt();
}

void Shell::result() {
    const auto& processes = sched.getProcesses();

    if (processes.empty()) {
        cout << "\nNo processes available.\n\n";
        return;
    }

    cout << "\n";
    cout << "================================================================================\n";
    cout << left
              << setw(8)  << "PID"
              << setw(10) << "Arrival"
              << setw(8)  << "Burst"
              << setw(8)  << "Start"
              << setw(8)  << "End"
              << setw(14) << "Turnaround"
              << setw(10) << "Waiting"
              << setw(10) << "Response"
              << '\n';
    cout << "--------------------------------------------------------------------------------\n";

    double totalWaiting = 0;
    double totalTurnaround = 0;
    double totalResponse = 0;

    for (const auto& p : processes) {
        cout << left
                  << setw(8)  << p.getPid()
                  << setw(10) << p.getArrival()
                  << setw(8)  << p.getBurst()
                  << setw(8)  << p.getStartTime()
                  << setw(8)  << p.getEndTime()
                  << setw(14) << p.getTurnaroundTime()
                  << setw(10) << p.getWaitingTime()
                  << setw(10) << p.getResponseTime()
                  << '\n';

        totalWaiting += p.getWaitingTime();
        totalTurnaround += p.getTurnaroundTime();
        totalResponse += p.getResponseTime();
    }

    cout << "================================================================================\n";

    double count = static_cast<double>(processes.size());
    cout << fixed << setprecision(2);
    cout << "Total Simulation Time : " << sched.get_current_time() << " units\n";
    cout << "Average Waiting Time  : " << (totalWaiting / count) << " units\n";
    cout << "Average Turnaround    : " << (totalTurnaround / count) << " units\n";
    cout << "Average Response      : " << (totalResponse / count) << " units\n";
    cout << "================================================================================\n\n";
}

void Shell::show_gantt() {
    const auto& results = sched.getResults();

    if (results.empty()) {
        cout << "\nNo scheduling results available.\n";
        cout << "Run FCFS first.\n\n";
        return;
    }

    gantt::display(results);
}

void Shell::clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[1H";
#endif
}

void Shell::help() {
    cout << "\n";
    cout << "========================================\n";
    cout << "          MiniKERNAL V1 Commands           \n";
    cout << "========================================\n";
    cout << "create        - Create a new process\n";
    cout << "list          - List all processes\n";
    cout << "FCFS          - Run FCFS scheduling\n";
    cout << "SJF           - Run SJF scheduling\n";
    cout << "SRTF          - Run Shortest Remaining Time First scheduling\n";
    cout << "RR            - Run Round Robin scheduling\n";
    cout << "Priority      - Run Priority scheduling\n";
    cout << "result        - Show results\n";
    cout << "gantt         - Display CPU Gantt chart\n";
    cout << "reset         - Reset scheduler to initial state\n";
    cout << "clear         - Clear the screen\n";
    cout << "help          - Show this help message\n";
    cout << "exit          - Exit the shell\n";
    cout << "========================================\n\n";
}