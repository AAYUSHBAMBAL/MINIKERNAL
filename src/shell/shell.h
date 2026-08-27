#ifndef SHELL_H
#define SHELL_H

#include <iostream>
#include <string>
#include "../scheduler/scheduler.h"
#include "../gantt/gantt.h"

class Shell {
private:
    scheduler sched;

    void create_process();
    void list_processes();
    void runFCFS();
    void runSJF();
    void runSRTF();
    void runRoundRobin();
    void runPriority();
    void result();
    void show_gantt();
    void help();
    void clear_screen();
    void execute_command(const std::string& command);

public:
    void start();
};

#endif
