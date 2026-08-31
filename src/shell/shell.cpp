#include "shell.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <algorithm>

using namespace std;

Shell::Shell() : kernel(2), lastAlgorithm("None") {}

vector<string> Shell::tokenize(const string& str) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

void Shell::start() {
    string line;

    cout << "\n";
    cout << "====================================================\n";
    cout << "           MiniKERNAL V1 Operating System           \n";
    cout << "  Process Management & CPU Scheduling Environment   \n";
    cout << "====================================================\n";
    cout << "Type 'help' to see available commands.\n\n";

    while (true) {
        cout << "MiniKERNAL:" << kernel.getVFS().getCurrentPath() << ">> ";
        if (!getline(cin, line)) {
            break;
        }

        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == string::npos) continue;
        size_t last = line.find_last_not_of(" \t\r\n");
        line = line.substr(first, (last - first + 1));

        if (line.empty() || line[0] == '#') continue;

        if (line == "exit" || line == "quit") {
            cout << "Shutting down MiniKERNAL...\n";
            break;
        }

        execute_command(line);
    }
}

void Shell::execute_command(const string& inputLine) {
    vector<string> tokens = tokenize(inputLine);
    if (tokens.empty()) return;

    string cmd = tokens[0];
    transform(cmd.begin(), cmd.end(), cmd.begin(), ::tolower);

    if (cmd == "create" || cmd == "add") {
        create_process(tokens);
    }
    else if (cmd == "list" || cmd == "ps") {
        list_processes();
    }
    else if (cmd == "terminate" || cmd == "kill") {
        terminate_process(tokens);
    }
    else if (cmd == "remove") {
        remove_process(tokens);
    }
    else if (cmd == "block") {
        block_process(tokens);
    }
    else if (cmd == "unblock") {
        unblock_process(tokens);
    }
    else if (cmd == "tick") {
        handle_tick(tokens);
    }
    else if (cmd == "timer") {
        handle_timer_config(tokens);
    }
    else if (cmd == "sim" || cmd == "simulate") {
        handle_sim(tokens);
    }
    else if (cmd == "step") {
        handle_step(tokens);
    }
    else if (cmd == "fcfs") {
        runFCFS();
    }
    else if (cmd == "sjf") {
        runSJF();
    }
    else if (cmd == "srtf") {
        runSRTF();
    }
    else if (cmd == "rr") {
        runRoundRobin(tokens);
    }
    else if (cmd == "priority") {
        runPriority();
    }
    else if (cmd == "compare") {
        compareAlgorithms();
    }
    else if (cmd == "result" || cmd == "metrics") {
        result();
    }
    else if (cmd == "gantt") {
        show_gantt();
    }
    else if (cmd == "switches" || cmd == "cs") {
        show_context_switches();
    }
    else if (cmd == "mem" || cmd == "memory") {
        handle_memory(tokens);
    }
    else if (cmd == "pwd") {
        handle_pwd();
    }
    else if (cmd == "mkdir") {
        handle_mkdir(tokens);
    }
    else if (cmd == "touch" || cmd == "create_file" || cmd == "mkfile") {
        handle_touch(tokens);
    }
    else if (cmd == "ls" || cmd == "dir") {
        handle_ls(tokens);
    }
    else if (cmd == "cd") {
        handle_cd(tokens);
    }
    else if (cmd == "rm") {
        if (tokens.size() >= 2 && tokens[1].find_first_not_of("0123456789") == string::npos && kernel.getProcessManager().containsProcess(stoi(tokens[1]))) {
            remove_process(tokens);
        } else {
            handle_rm(tokens);
        }
    }
    else if (cmd == "rmdir") {
        handle_rmdir(tokens);
    }
    else if (cmd == "cat" || cmd == "read") {
        handle_cat(tokens);
    }
    else if (cmd == "write") {
        handle_write(tokens, inputLine);
    }
    else if (cmd == "append") {
        handle_append(tokens, inputLine);
    }
    else if (cmd == "tree") {
        handle_tree();
    }
    else if (cmd == "clear" || cmd == "cls") {
        clear_screen();
    }
    else if (cmd == "reset") {
        reset();
    }
    else if (cmd == "help") {
        help();
    }
    else {
        cout << "[Error] Unknown command: '" << tokens[0] << "'\n";
        cout << "Type 'help' to see available commands.\n\n";
    }
}

void Shell::create_process(const vector<string>& args) {
    int pid = 0, arrival = 0, burst = 0, priority = 0, parent = 0;
    int memSize = 0;
    AllocationStrategy strat = AllocationStrategy::FIRST_FIT;

    if (args.size() >= 4) {
        try {
            pid = stoi(args[1]);
            arrival = stoi(args[2]);
            burst = stoi(args[3]);
            if (args.size() >= 5) priority = stoi(args[4]);
            if (args.size() >= 6) parent = stoi(args[5]);
            if (args.size() >= 7) memSize = stoi(args[6]);
            if (args.size() >= 8) {
                string s = args[7];
                transform(s.begin(), s.end(), s.begin(), ::tolower);
                if (s == "best" || s == "bestfit") strat = AllocationStrategy::BEST_FIT;
                else if (s == "worst" || s == "worstfit") strat = AllocationStrategy::WORST_FIT;
            }
        }
        catch (...) {
            cout << "[Error] Invalid arguments. Expected integers: create <pid> <arrival> <burst> [priority] [parent] [memSize] [first|best|worst]\n\n";
            return;
        }
    }
    else {
        cout << "Enter PID (0 for auto-assign): ";
        if (!(cin >> pid)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for PID.\n\n"; return; }

        cout << "Enter Arrival time: ";
        if (!(cin >> arrival)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for Arrival time.\n\n"; return; }

        cout << "Enter Burst time: ";
        if (!(cin >> burst)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for Burst time.\n\n"; return; }

        cout << "Enter Priority (default 0): ";
        if (!(cin >> priority)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for Priority.\n\n"; return; }

        cout << "Enter Parent PID (0 for none): ";
        if (!(cin >> parent)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for Parent PID.\n\n"; return; }

        cout << "Enter Memory Size required (0 for none): ";
        if (!(cin >> memSize)) { cin.clear(); cin.ignore(1000, '\n'); memSize = 0; }

        if (memSize > 0) {
            cout << "Enter Allocation Strategy (1: First-Fit, 2: Best-Fit, 3: Worst-Fit): ";
            int choice = 1;
            if (cin >> choice) {
                if (choice == 2) strat = AllocationStrategy::BEST_FIT;
                else if (choice == 3) strat = AllocationStrategy::WORST_FIT;
            } else {
                cin.clear();
            }
        }
        cin.ignore(1000, '\n');
    }

    if (pid < 0) {
        cout << "[Error] PID cannot be negative.\n\n";
        return;
    }
    if (arrival < 0) {
        cout << "[Error] Arrival time cannot be negative.\n\n";
        return;
    }
    if (burst <= 0) {
        cout << "[Error] Burst time must be greater than 0.\n\n";
        return;
    }
    if (memSize < 0) {
        cout << "[Error] Memory size cannot be negative.\n\n";
        return;
    }

    process* p = nullptr;
    if (pid == 0) {
        p = kernel.createProcess(arrival, burst, priority, parent);
    } else {
        if (kernel.getProcessManager().containsProcess(pid)) {
            cout << "[Error] Process with PID " << pid << " already exists in Process Table.\n\n";
            return;
        }
        p = kernel.createProcessWithPid(pid, arrival, burst, priority, parent);
    }

    if (p) {
        cout << "[+] Process created successfully: PID " << p->getPid()
             << " [Arrival=" << p->getArrival() << ", Burst=" << p->getBurst()
             << ", Priority=" << p->getPriority()
             << ", Parent=" << p->getParentPid() << "]\n";

        if (memSize > 0) {
            bool ok = kernel.allocateMemory(p->getPid(), memSize, strat);
            if (ok) {
                cout << "[+] Memory allocated: " << memSize << " units assigned to PID " << p->getPid() << ".\n";
            } else {
                cout << "[-] Warning: Process created, but memory allocation of " << memSize << " units failed (OOM/Fragmentation).\n";
            }
        }
        cout << "\n";
    } else {
        cout << "[Error] Failed to create process.\n\n";
    }
}

void Shell::list_processes() {
    auto procs = kernel.getProcessManager().getProcessList();

    if (procs.empty()) {
        cout << "\n[i] Process Table is empty. No processes available.\n";
        cout << "Use 'create' to add a new process.\n\n";
        return;
    }

    cout << "\n========================================================================================\n";
    cout << "                                  PROCESS TABLE                                         \n";
    cout << "========================================================================================\n";
    cout << left
         << setw(6)  << "PID"
         << setw(10) << "Parent"
         << setw(10) << "Arrival"
         << setw(8)  << "Burst"
         << setw(11) << "Remaining"
         << setw(10) << "Priority"
         << setw(13) << "State"
         << "Children\n";
    cout << "----------------------------------------------------------------------------------------\n";

    for (const auto& p : procs) {
        string stateStr;
        switch (p.getState()) {
            case Process_State::NEW:        stateStr = "NEW"; break;
            case Process_State::READY:      stateStr = "READY"; break;
            case Process_State::RUNNING:    stateStr = "RUNNING"; break;
            case Process_State::WAITING:    stateStr = "WAITING"; break;
            case Process_State::TERMINATED: stateStr = "TERMINATED"; break;
        }

        auto children = kernel.getProcessManager().getChildren(p.getPid());
        string childStr = "";
        if (children.empty()) {
            childStr = "-";
        } else {
            for (size_t i = 0; i < children.size(); i++) {
                childStr += to_string(children[i]) + (i + 1 < children.size() ? "," : "");
            }
        }

        cout << left
             << setw(6)  << p.getPid()
             << setw(10) << (p.getParentPid() == 0 ? "None" : to_string(p.getParentPid()))
             << setw(10) << p.getArrival()
             << setw(8)  << p.getBurst()
             << setw(11) << p.getRemainingTime()
             << setw(10) << p.getPriority()
             << setw(13) << stateStr
             << childStr << "\n";
    }
    cout << "========================================================================================\n";
    cout << "Total Processes: " << procs.size() << "\n\n";
}

void Shell::terminate_process(const vector<string>& args) {
    if (args.size() < 2) {
        cout << "Usage: terminate <pid> or kill <pid>\n\n";
        return;
    }
    try {
        int pid = stoi(args[1]);
        if (kernel.terminateProcess(pid)) {
            cout << "[+] Process " << pid << " marked as TERMINATED.\n\n";
        } else {
            cout << "[Error] Process " << pid << " not found.\n\n";
        }
    } catch (...) {
        cout << "[Error] Invalid PID format.\n\n";
    }
}

void Shell::remove_process(const vector<string>& args) {
    if (args.size() < 2) {
        cout << "Usage: remove <pid> or rm <pid>\n\n";
        return;
    }
    try {
        int pid = stoi(args[1]);
        if (kernel.removeProcess(pid)) {
            cout << "[+] Process " << pid << " removed from Process Table.\n\n";
        } else {
            cout << "[Error] Process " << pid << " not found.\n\n";
        }
    } catch (...) {
        cout << "[Error] Invalid PID format.\n\n";
    }
}

void Shell::block_process(const vector<string>& args) {
    if (args.size() < 2) {
        cout << "Usage: block <pid>  (Simulates I/O request -> WAITING)\n\n";
        return;
    }
    try {
        int pid = stoi(args[1]);
        if (kernel.blockProcess(pid)) {
            cout << "[+] Process " << pid << " state changed to WAITING (I/O Blocked).\n\n";
        } else {
            cout << "[Error] Process " << pid << " not found.\n\n";
        }
    } catch (...) {
        cout << "[Error] Invalid PID format.\n\n";
    }
}

void Shell::unblock_process(const vector<string>& args) {
    if (args.size() < 2) {
        cout << "Usage: unblock <pid>  (Simulates I/O completion -> READY)\n\n";
        return;
    }
    try {
        int pid = stoi(args[1]);
        if (kernel.unblockProcess(pid)) {
            cout << "[+] Process " << pid << " state changed to READY (I/O Complete).\n\n";
        } else {
            process* p = kernel.getProcessManager().getProcess(pid);
            if (!p) {
                cout << "[Error] Process " << pid << " not found.\n\n";
            } else {
                cout << "[Error] Process " << pid << " is not in WAITING state.\n\n";
            }
        }
    } catch (...) {
        cout << "[Error] Invalid PID format.\n\n";
    }
}

void Shell::handle_tick(const vector<string>& args) {
    int count = 1;
    if (args.size() >= 2) {
        try {
            count = stoi(args[1]);
        } catch (...) {
            cout << "[Error] Invalid tick count.\n\n";
            return;
        }
    }
    if (count <= 0) count = 1;

    for (int i = 0; i < count; i++) {
        kernel.tick();
    }
    cout << "[Timer] Clock advanced to tick: " << kernel.getCurrentTime() << "\n\n";
}

void Shell::handle_timer_config(const vector<string>& args) {
    if (args.size() >= 2) {
        try {
            int interval = stoi(args[1]);
            if (interval <= 0) {
                cout << "[Error] Timer interval must be greater than 0.\n\n";
                return;
            }
            kernel.getTimer().setInterruptInterval(interval);
            cout << "[+] Timer interrupt interval set to " << interval << " ticks.\n\n";
        } catch (...) {
            cout << "[Error] Invalid timer interval.\n\n";
        }
    } else {
        cout << "[Timer Status] Current Tick: " << kernel.getTimer().getCurrentTick()
             << " | Interrupt Interval: " << kernel.getTimer().getInterruptInterval() << " ticks\n\n";
    }
}

void Shell::handle_sim(const vector<string>& args) {
    auto procs = kernel.getProcessManager().getProcessList();
    if (procs.empty()) {
        cout << "\n[Error] No processes available to simulate. Create processes first.\n\n";
        return;
    }

    SchedulingAlgorithm algo = SchedulingAlgorithm::FCFS;
    string algoName = "FCFS";
    int quantum = 2;

    if (args.size() >= 2) {
        string a = args[1];
        transform(a.begin(), a.end(), a.begin(), ::tolower);
        if (a == "fcfs") { algo = SchedulingAlgorithm::FCFS; algoName = "FCFS"; }
        else if (a == "sjf") { algo = SchedulingAlgorithm::SJF; algoName = "SJF"; }
        else if (a == "srtf") { algo = SchedulingAlgorithm::SRTF; algoName = "SRTF"; }
        else if (a == "rr") { algo = SchedulingAlgorithm::ROUND_ROBIN; algoName = "Round Robin"; }
        else if (a == "priority") { algo = SchedulingAlgorithm::PRIORITY; algoName = "Priority"; }
        else {
            cout << "[Error] Unknown algorithm: '" << args[1] << "'. Options: fcfs, sjf, srtf, rr, priority\n\n";
            return;
        }
    }

    if (args.size() >= 3) {
        try {
            quantum = stoi(args[2]);
            if (quantum <= 0) quantum = 2;
        } catch (...) {
            quantum = 2;
        }
    }

    lastAlgorithm = algoName;
    cout << "\n[+] Starting Kernel unified CPU simulation [" << algoName << "]...\n";
    kernel.runSimulation(algo, quantum);
    cout << "[+] Simulation complete. Total Time: " << kernel.getScheduler().get_current_time() << " units\n\n";
    show_gantt();
}

void Shell::handle_step(const vector<string>& args) {
    auto procs = kernel.getProcessManager().getProcessList();
    if (procs.empty()) {
        cout << "\n[Error] No processes available. Create processes first.\n\n";
        return;
    }

    int steps = 1;
    if (args.size() >= 2) {
        try {
            steps = stoi(args[1]);
            if (steps <= 0) steps = 1;
        } catch (...) {
            steps = 1;
        }
    }

    if (kernel.getScheduler().getCurrentAlgorithm() == SchedulingAlgorithm::NONE) {
        lastAlgorithm = "Step (SRTF)";
        kernel.startSimulation(SchedulingAlgorithm::SRTF, 2);
        cout << "[Kernel] Simulation initialized with SRTF policy.\n";
    } else if (kernel.isSimulationFinished()) {
        cout << "[i] Simulation already completed at tick " << kernel.getCurrentTime()
             << ". Use 'sim <algo>' or 'reset' to start a new simulation.\n\n";
        return;
    }

    for (int i = 0; i < steps; i++) {
        if (kernel.isSimulationFinished()) {
            cout << "[Kernel] Simulation has finished. All processes completed.\n";
            break;
        }
        int prevTick = kernel.getCurrentTime();
        bool active = kernel.stepSimulation(1);
        int curPid = kernel.getCurrentPid();

        cout << "  Tick " << setw(3) << prevTick << " -> " << setw(3) << kernel.getCurrentTime()
             << " | CPU: " << (curPid == -1 ? "IDLE" : ("Running P" + to_string(curPid))) << "\n";

        if (!active) {
            cout << "[Kernel] All processes finished at tick " << kernel.getCurrentTime() << ".\n";
            break;
        }
    }
    cout << "\n";
}

void Shell::runFCFS() {
    auto procs = kernel.getProcessManager().getProcessList();
    if (procs.empty()) {
        cout << "\n[Error] No processes available to schedule. Create processes first.\n\n";
        return;
    }
    lastAlgorithm = "FCFS";
    kernel.runFCFS();
    cout << "\n[+] Executing First-Come, First-Served (FCFS) Scheduling...\n";
    cout << "FCFS scheduling completed. Total Time: " << kernel.getScheduler().get_current_time() << " units\n\n";
    show_gantt();
}

void Shell::runSJF() {
    auto procs = kernel.getProcessManager().getProcessList();
    if (procs.empty()) {
        cout << "\n[Error] No processes available to schedule. Create processes first.\n\n";
        return;
    }
    lastAlgorithm = "SJF";
    kernel.runSJF();
    cout << "\n[+] Executing Shortest Job First (SJF Non-Preemptive) Scheduling...\n";
    cout << "SJF scheduling completed. Total Time: " << kernel.getScheduler().get_current_time() << " units\n\n";
    show_gantt();
}

void Shell::runSRTF() {
    auto procs = kernel.getProcessManager().getProcessList();
    if (procs.empty()) {
        cout << "\n[Error] No processes available to schedule. Create processes first.\n\n";
        return;
    }
    lastAlgorithm = "SRTF";
    kernel.runSRTF();
    cout << "\n[+] Executing Shortest Remaining Time First (SRTF Preemptive) Scheduling...\n";
    cout << "SRTF scheduling completed. Total Time: " << kernel.getScheduler().get_current_time() << " units\n\n";
    show_gantt();
}

void Shell::runRoundRobin(const vector<string>& args) {
    auto procs = kernel.getProcessManager().getProcessList();
    if (procs.empty()) {
        cout << "\n[Error] No processes available to schedule. Create processes first.\n\n";
        return;
    }

    int quantum = 2;
    if (args.size() >= 2) {
        try {
            quantum = stoi(args[1]);
        } catch (...) {
            cout << "[Error] Invalid time quantum.\n\n";
            return;
        }
    } else {
        cout << "Enter Time Quantum (default 2): ";
        string qStr;
        if (getline(cin, qStr) && !qStr.empty()) {
            try {
                quantum = stoi(qStr);
            } catch (...) {
                cout << "[Error] Invalid time quantum.\n\n";
                return;
            }
        }
    }

    if (quantum <= 0) {
        cout << "[Error] Time quantum must be greater than 0.\n\n";
        return;
    }

    lastAlgorithm = "Round Robin (q=" + to_string(quantum) + ")";
    kernel.runRoundRobin(quantum);
    cout << "\n[+] Executing Round Robin (RR) Scheduling with Quantum = " << quantum << "...\n";
    cout << "Round Robin scheduling completed. Total Time: " << kernel.getScheduler().get_current_time() << " units\n\n";
    show_gantt();
}

void Shell::runPriority() {
    auto procs = kernel.getProcessManager().getProcessList();
    if (procs.empty()) {
        cout << "\n[Error] No processes available to schedule. Create processes first.\n\n";
        return;
    }
    lastAlgorithm = "Priority";
    kernel.runPriority();
    cout << "\n[+] Executing Priority (Non-Preemptive) Scheduling...\n";
    cout << "Priority scheduling completed. Total Time: " << kernel.getScheduler().get_current_time() << " units\n\n";
    show_gantt();
}

void Shell::compareAlgorithms() {
    auto procs = kernel.getProcessManager().getProcessList();
    if (procs.empty()) {
        cout << "\n[Error] No processes available for comparison. Create processes first.\n\n";
        return;
    }

    struct AlgoResult {
        string name;
        int totalTime;
        int contextSwitches;
        double avgWaiting;
        double avgTurnaround;
        double avgResponse;
    };

    vector<AlgoResult> comparison;

    auto calculateMetrics = [](const string& name, scheduler& s) -> AlgoResult {
        const auto& pList = s.getProcesses();
        double tw = 0, tt = 0, tr = 0;
        for (const auto& p : pList) {
            tw += p.getWaitingTime();
            tt += p.getTurnaroundTime();
            tr += p.getResponseTime();
        }
        double n = static_cast<double>(pList.size());
        return { name, s.get_current_time(), s.getContextSwitchCount(), tw / n, tt / n, tr / n };
    };

    scheduler& sched = kernel.getScheduler();

    // 1. FCFS
    sched.loadProcesses(procs);
    sched.runFCFS();
    comparison.push_back(calculateMetrics("FCFS", sched));

    // 2. SJF
    sched.loadProcesses(procs);
    sched.runSJF();
    comparison.push_back(calculateMetrics("SJF", sched));

    // 3. SRTF
    sched.loadProcesses(procs);
    sched.runSRTF();
    comparison.push_back(calculateMetrics("SRTF", sched));

    // 4. RR (q=2)
    sched.loadProcesses(procs);
    sched.runRoundRobin(2);
    comparison.push_back(calculateMetrics("RR (q=2)", sched));

    // 5. Priority
    sched.loadProcesses(procs);
    sched.runPriority();
    comparison.push_back(calculateMetrics("Priority", sched));

    cout << "\n===================================================================================================\n";
    cout << "                                    SCHEDULER COMPARISON SUITE                                     \n";
    cout << "===================================================================================================\n";
    cout << left
         << setw(16) << "Algorithm"
         << setw(13) << "Total Time"
         << setw(15) << "Ctx Switches"
         << setw(16) << "Avg Waiting"
         << setw(18) << "Avg Turnaround"
         << "Avg Response\n";
    cout << "---------------------------------------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    for (const auto& res : comparison) {
        cout << left
             << setw(16) << res.name
             << setw(13) << res.totalTime
             << setw(15) << res.contextSwitches
             << setw(16) << res.avgWaiting
             << setw(18) << res.avgTurnaround
             << res.avgResponse << "\n";
    }
    cout << "===================================================================================================\n\n";
}

void Shell::result() {
    const auto& processes = kernel.getScheduler().getProcesses();

    if (processes.empty()) {
        cout << "\n[Error] No scheduling results available. Run a scheduling algorithm first (e.g. 'fcfs', 'srtf').\n\n";
        return;
    }

    cout << "\n================================================================================\n";
    cout << "              SCHEDULING EXECUTION METRICS (" << lastAlgorithm << ")\n";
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
    cout << "Total Simulation Time   : " << kernel.getScheduler().get_current_time() << " units\n";
    cout << "Total Context Switches  : " << kernel.getScheduler().getContextSwitchCount() << "\n";
    cout << "Average Waiting Time    : " << (totalWaiting / count) << " units\n";
    cout << "Average Turnaround Time : " << (totalTurnaround / count) << " units\n";
    cout << "Average Response Time   : " << (totalResponse / count) << " units\n";
    cout << "================================================================================\n\n";
}

void Shell::show_gantt() {
    const auto& results = kernel.getScheduler().getResults();

    if (results.empty()) {
        cout << "\n[Error] No scheduling timeline available. Run an algorithm first.\n\n";
        return;
    }

    gantt::display(results);
}

void Shell::show_context_switches() {
    const auto& switches = kernel.getScheduler().getContextSwitches();

    if (switches.empty()) {
        cout << "\n[i] No context switches recorded for '" << lastAlgorithm << "'.\n";
        if (kernel.getScheduler().getProcesses().empty()) {
            cout << "Run a scheduling algorithm first.\n\n";
        } else {
            cout << "Process execution completed without preemption or task switching.\n\n";
        }
        return;
    }

    cout << "\n================================================================================\n";
    cout << "               CONTEXT SWITCH TIMELINE (" << lastAlgorithm << ")\n";
    cout << "================================================================================\n";
    cout << left
         << setw(8)  << "Step"
         << setw(12) << "Time (tick)"
         << setw(14) << "From Process"
         << setw(14) << "To Process"
         << "Action\n";
    cout << "--------------------------------------------------------------------------------\n";

    int step = 1;
    for (const auto& cs : switches) {
        cout << left
             << setw(8)  << step++
             << setw(12) << cs.time
             << setw(14) << ("P" + to_string(cs.fromPid))
             << setw(14) << ("P" + to_string(cs.toPid))
             << "Context Switch / Preempt\n";
    }
    cout << "================================================================================\n";
    cout << "Total Context Switches: " << switches.size() << "\n\n";
}

void Shell::clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[1H";
#endif
}

void Shell::reset() {
    kernel.reset();
    lastAlgorithm = "None";
    cout << "\n[+] Kernel & Process Manager reset to initial state. All processes cleared.\n\n";
}

void Shell::handle_memory(const vector<string>& args) {
    if (args.size() == 1 || (args.size() >= 2 && (args[1] == "status" || args[1] == "show" || args[1] == "list"))) {
        kernel.getMemoryManager().displayMemory();
        return;
    }

    string sub = args[1];
    transform(sub.begin(), sub.end(), sub.begin(), ::tolower);

    if (sub == "alloc" || sub == "allocate") {
        int pid = 0;
        int size = 0;
        AllocationStrategy strat = AllocationStrategy::FIRST_FIT;
        string stratName = "FIRST FIT";

        if (args.size() >= 4) {
            try {
                pid = stoi(args[2]);
                size = stoi(args[3]);
                if (args.size() >= 5) {
                    string s = args[4];
                    transform(s.begin(), s.end(), s.begin(), ::tolower);
                    if (s == "best" || s == "bestfit") { strat = AllocationStrategy::BEST_FIT; stratName = "BEST FIT"; }
                    else if (s == "worst" || s == "worstfit") { strat = AllocationStrategy::WORST_FIT; stratName = "WORST FIT"; }
                }
            }
            catch (...) {
                cout << "[Error] Invalid arguments. Expected integers: mem alloc <pid> <size> [first|best|worst]\n\n";
                return;
            }
        }
        else {
            cout << "Enter Process PID to allocate memory for: ";
            if (!(cin >> pid)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for PID.\n\n"; return; }

            cout << "Enter Memory Size to allocate: ";
            if (!(cin >> size)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for Memory Size.\n\n"; return; }

            cout << "Enter Allocation Strategy (1: First-Fit, 2: Best-Fit, 3: Worst-Fit): ";
            int choice = 1;
            if (cin >> choice) {
                if (choice == 2) { strat = AllocationStrategy::BEST_FIT; stratName = "BEST FIT"; }
                else if (choice == 3) { strat = AllocationStrategy::WORST_FIT; stratName = "WORST FIT"; }
            } else {
                cin.clear();
            }
            cin.ignore(1000, '\n');
        }

        if (pid < 0) {
            cout << "[Error] PID cannot be negative.\n\n";
            return;
        }
        if (size <= 0) {
            cout << "[Error] Size must be greater than 0.\n\n";
            return;
        }

        bool ok = kernel.allocateMemory(pid, size, strat);
        if (ok) {
            cout << "[+] Allocated " << size << " units to PID " << pid << " using " << stratName << ".\n";
            kernel.getMemoryManager().displayMemory();
        } else {
            int extFrag = kernel.getMemoryManager().getExternalFragmentation(size);
            cout << "[-] Allocation failed for PID " << pid << " (requested " << size << " units).\n";
            if (extFrag > 0) {
                cout << "[!] External Fragmentation Detected: Total free memory is " << extFrag 
                     << " units, but largest contiguous block is only " 
                     << kernel.getMemoryManager().getLargestFreeBlockSize() << " units!\n\n";
            } else {
                cout << "[!] Reason: Out of memory (Total free: " << kernel.getMemoryManager().getFreeMemory() << " units).\n\n";
            }
        }
    }
    else if (sub == "free" || sub == "dealloc") {
        int pid = 0;
        if (args.size() >= 3) {
            try {
                pid = stoi(args[2]);
            }
            catch (...) {
                cout << "[Error] Invalid PID format.\n\n";
                return;
            }
        }
        else {
            cout << "Enter Process PID to free memory: ";
            if (!(cin >> pid)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input for PID.\n\n"; return; }
            cin.ignore(1000, '\n');
        }

        bool ok = kernel.deallocateMemory(pid);
        if (ok) {
            cout << "[+] Memory for PID " << pid << " deallocated and adjacent free blocks coalesced.\n";
            kernel.getMemoryManager().displayMemory();
        } else {
            cout << "[Error] No active memory allocation found for PID " << pid << ".\n\n";
        }
    }
    else if (sub == "reset") {
        int sz = 100;
        if (args.size() >= 3) {
            try {
                sz = stoi(args[2]);
                if (sz <= 0) sz = 100;
            } catch (...) {}
        }
        kernel.getMemoryManager() = MemoryManager(sz);
        cout << "[+] Physical memory reset with capacity of " << sz << " units.\n";
        kernel.getMemoryManager().displayMemory();
    }
    else if (sub == "test" || sub == "demo") {
        cout << "\n[+] Running Interactive Memory Manager Demo & Strategy Test...\n";
        MemoryManager testMem(120);
        cout << "Step 1: Created 120-unit memory pool.\n";
        testMem.allocate(1, 20, AllocationStrategy::FIRST_FIT);
        testMem.allocate(2, 30, AllocationStrategy::FIRST_FIT);
        testMem.allocate(3, 40, AllocationStrategy::FIRST_FIT);
        testMem.allocate(4, 30, AllocationStrategy::FIRST_FIT);
        cout << "Step 2: Allocated P1(20), P2(30), P3(40), P4(30). Total Used: " << testMem.getUsedMemory() << " units.\n";
        testMem.displayMemory();

        cout << "Step 3: Freeing P2 and P4 (creating non-contiguous holes)...\n";
        testMem.deallocate(2);
        testMem.deallocate(4);
        testMem.displayMemory();

        cout << "Step 4: Testing Best Fit: Allocating 25 units for P5 (should fit in 30-hole [20-50), slack=5)...\n";
        testMem.allocate(5, 25, AllocationStrategy::BEST_FIT);
        testMem.displayMemory();

        cout << "Step 5: Freeing all processes to demonstrate 3-way coalescing back to single 120-unit block...\n";
        testMem.deallocate(1);
        testMem.deallocate(3);
        testMem.deallocate(5);
        testMem.displayMemory();
        cout << "[+] Memory demo completed successfully!\n\n";
    }
    else {
        cout << "[Error] Unknown memory subcommand: '" << sub << "'.\n";
        cout << "Usage:\n";
        cout << "  mem status                               - Display memory table\n";
        cout << "  mem alloc <pid> <size> [first|best|worst] - Allocate memory for process\n";
        cout << "  mem free <pid>                           - Deallocate memory & coalesce\n";
        cout << "  mem reset [size]                         - Reset memory pool\n";
        cout << "  mem test                                 - Run interactive demo/verification\n\n";
    }
}

void Shell::handle_pwd() {
    cout << kernel.getVFS().getCurrentPath() << "\n\n";
}

void Shell::handle_mkdir(const vector<string>& args) {
    string name = "";
    if (args.size() >= 2) {
        name = args[1];
    } else {
        cout << "Enter directory name: ";
        if (!(cin >> name)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input.\n\n"; return; }
        cin.ignore(1000, '\n');
    }

    if (kernel.getVFS().createDirectory(name)) {
        cout << "[+] Directory '" << name << "' created successfully.\n\n";
    } else {
        cout << "[Error] Failed to create directory '" << name << "' (Name already exists or invalid path).\n\n";
    }
}

void Shell::handle_touch(const vector<string>& args) {
    string name = "";
    if (args.size() >= 2) {
        name = args[1];
    } else {
        cout << "Enter file name: ";
        if (!(cin >> name)) { cin.clear(); cin.ignore(1000, '\n'); cout << "[Error] Invalid input.\n\n"; return; }
        cin.ignore(1000, '\n');
    }

    if (kernel.getVFS().createFile(name)) {
        cout << "[+] File '" << name << "' created successfully.\n\n";
    } else {
        cout << "[Error] Failed to create file '" << name << "' (Name already exists or invalid path).\n\n";
    }
}

void Shell::handle_ls(const vector<string>& args) {
    string path = "";
    if (args.size() >= 2) {
        path = args[1];
    }
    cout << "\nDirectory listing for: " << (path.empty() ? kernel.getVFS().getCurrentPath() : path) << "\n";
    kernel.getVFS().listDirectory(path);
}

void Shell::handle_cd(const vector<string>& args) {
    string path = "";
    if (args.size() >= 2) {
        path = args[1];
    } else {
        cout << "Enter directory path (e.g. .. or / or name): ";
        if (!(cin >> path)) { cin.clear(); cin.ignore(1000, '\n'); return; }
        cin.ignore(1000, '\n');
    }

    if (!kernel.getVFS().changeDirectory(path)) {
        cout << "[Error] cd: '" << path << "': No such directory.\n\n";
    }
}

void Shell::handle_rm(const vector<string>& args) {
    string name = "";
    if (args.size() >= 2) {
        name = args[1];
    } else {
        cout << "Enter file/directory name to remove: ";
        if (!(cin >> name)) { cin.clear(); cin.ignore(1000, '\n'); return; }
        cin.ignore(1000, '\n');
    }

    if (kernel.getVFS().removeNode(name)) {
        cout << "[+] Removed '" << name << "' successfully.\n\n";
    } else {
        cout << "[Error] Failed to remove '" << name << "' (Not found or non-empty directory).\n\n";
    }
}

void Shell::handle_rmdir(const vector<string>& args) {
    string name = "";
    if (args.size() >= 2) {
        name = args[1];
    } else {
        cout << "Enter empty directory name to remove: ";
        if (!(cin >> name)) { cin.clear(); cin.ignore(1000, '\n'); return; }
        cin.ignore(1000, '\n');
    }

    if (kernel.getVFS().removeDirectory(name)) {
        cout << "[+] Directory '" << name << "' removed successfully.\n\n";
    } else {
        cout << "[Error] Failed to remove directory '" << name << "' (Not found or not empty).\n\n";
    }
}

void Shell::handle_cat(const vector<string>& args) {
    string path = "";
    if (args.size() >= 2) {
        path = args[1];
    } else {
        cout << "Enter file path to read: ";
        if (!(cin >> path)) { cin.clear(); cin.ignore(1000, '\n'); return; }
        cin.ignore(1000, '\n');
    }

    if (!kernel.getVFS().readFile(path)) {
        cout << "[Error] cat: '" << path << "': No such file.\n\n";
    } else {
        cout << "\n";
    }
}

void Shell::handle_write(const vector<string>& args, const string& rawLine) {
    string path = "";
    string content = "";

    if (args.size() >= 2) {
        path = args[1];
        if (args.size() >= 3) {
            size_t pos = rawLine.find(path);
            if (pos != string::npos) {
                pos += path.length();
                while (pos < rawLine.length() && (rawLine[pos] == ' ' || rawLine[pos] == '\t')) pos++;
                if (pos < rawLine.length()) {
                    content = rawLine.substr(pos);
                }
            }
        } else {
            cout << "Enter text to write to '" << path << "': ";
            getline(cin, content);
        }
    } else {
        cout << "Enter file path: ";
        if (!(cin >> path)) { cin.clear(); cin.ignore(1000, '\n'); return; }
        cin.ignore(1000, '\n');
        cout << "Enter text to write: ";
        getline(cin, content);
    }

    if (kernel.getVFS().writeFile(path, content)) {
        cout << "[+] Written " << content.size() << " bytes to '" << path << "'.\n\n";
    } else {
        cout << "[Error] Failed to write to '" << path << "'.\n\n";
    }
}

void Shell::handle_append(const vector<string>& args, const string& rawLine) {
    string path = "";
    string content = "";

    if (args.size() >= 2) {
        path = args[1];
        if (args.size() >= 3) {
            size_t pos = rawLine.find(path);
            if (pos != string::npos) {
                pos += path.length();
                while (pos < rawLine.length() && (rawLine[pos] == ' ' || rawLine[pos] == '\t')) pos++;
                if (pos < rawLine.length()) {
                    content = rawLine.substr(pos);
                }
            }
        } else {
            cout << "Enter text to append to '" << path << "': ";
            getline(cin, content);
        }
    } else {
        cout << "Enter file path: ";
        if (!(cin >> path)) { cin.clear(); cin.ignore(1000, '\n'); return; }
        cin.ignore(1000, '\n');
        cout << "Enter text to append: ";
        getline(cin, content);
    }

    if (kernel.getVFS().appendFile(path, content)) {
        cout << "[+] Appended " << content.size() << " bytes to '" << path << "'.\n\n";
    } else {
        cout << "[Error] Failed to append to '" << path << "'.\n\n";
    }
}

void Shell::handle_tree() {
    cout << "\n====================================================\n";
    cout << "             VIRTUAL FILESYSTEM TREE                \n";
    cout << "====================================================\n";
    kernel.getVFS().printTree();
}

void Shell::help() {
    cout << "\n================================================================================\n";
    cout << "                        MiniKERNAL COMMAND REFERENCE                            \n";
    cout << "================================================================================\n";
    cout << " PROCESS MANAGEMENT:\n";
    cout << "   create [pid] [arr] [burst] [pri] [parent] [mem] - Create a new process (interactive or inline)\n";
    cout << "   list / ps                                       - Display all processes in Process Table\n";
    cout << "   terminate <pid> / kill <pid>                    - Transition process state to TERMINATED\n";
    cout << "   block <pid>                                     - Transition process state to WAITING (I/O)\n";
    cout << "   unblock <pid>                                   - Transition process state from WAITING to READY\n";
    cout << "   remove <pid>                                    - Delete process from Process Table\n\n";
    cout << " PHYSICAL MEMORY MANAGEMENT (V2):\n";
    cout << "   mem / mem status                                - Display physical memory status and block table\n";
    cout << "   mem alloc <pid> <size> [first|best|worst]       - Allocate RAM to process using policy\n";
    cout << "   mem free <pid>                                  - Free RAM and coalesce adjacent free blocks\n";
    cout << "   mem reset [size]                                - Re-initialize RAM pool with size (default 100)\n";
    cout << "   mem test / mem demo                             - Run interactive memory simulation test suite\n\n";
    cout << " VIRTUAL FILESYSTEM (VFS) (V2):\n";
    cout << "   pwd                                             - Print current working directory path\n";
    cout << "   mkdir [dirname]                                 - Create a new directory\n";
    cout << "   touch [filename] / mkfile                       - Create an empty file\n";
    cout << "   ls [path] / dir                                 - List directory contents with types & sizes\n";
    cout << "   cd [path]                                       - Change current directory (supports .., /, paths)\n";
    cout << "   cat [filepath] / read                           - Display file content\n";
    cout << "   write [filepath] [text...]                      - Overwrite content in a file\n";
    cout << "   append [filepath] [text...]                     - Append content to a file\n";
    cout << "   rm [name]                                       - Remove a file or empty directory\n";
    cout << "   rmdir [dirname]                                 - Remove an empty directory\n";
    cout << "   tree                                            - Display recursive hierarchical file tree\n\n";
    cout << " SIMULATION & TIMER:\n";
    cout << "   tick [count]                                    - Advance simulated CPU clock by count (default 1)\n";
    cout << "   timer [interval]                                - Inspect or set timer interrupt interval\n";
    cout << "   sim <fcfs|sjf|srtf|rr|priority> [quantum]       - Run unified Kernel simulation loop\n";
    cout << "   step [count]                                    - Step CPU simulation by N clock ticks\n\n";
    cout << " CPU SCHEDULING ALGORITHMS:\n";
    cout << "   fcfs                                            - First-Come, First-Served\n";
    cout << "   sjf                                             - Shortest Job First (Non-Preemptive)\n";
    cout << "   srtf                                            - Shortest Remaining Time First (Preemptive)\n";
    cout << "   rr [quantum]                                    - Round Robin (Default quantum = 2)\n";
    cout << "   priority                                        - Priority Scheduling (Non-Preemptive)\n";
    cout << "   compare                                         - Run & compare all 5 algorithms side-by-side\n\n";
    cout << " INSPECTION & METRICS:\n";
    cout << "   result / metrics                                - Show waiting, turnaround, and response metrics\n";
    cout << "   gantt                                           - Display visual CPU Gantt chart\n";
    cout << "   switches / cs                                   - Display context switch history & timeline\n\n";
    cout << " UTILITIES:\n";
    cout << "   reset                                           - Clear all processes, memory, and filesystem\n";
    cout << "   clear / cls                                     - Clear the console screen\n";
    cout << "   help                                            - Show this command reference\n";
    cout << "   exit / quit                                     - Shut down MiniKERNAL\n";
    cout << "================================================================================\n\n";
}