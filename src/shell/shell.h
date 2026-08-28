#ifndef SHELL_H
#define SHELL_H

#include <iostream>
#include <string>
#include <vector>
#include "../kernal/kernal.h"
#include "../gantt/gantt.h"

class Shell {
private:
    kernal kernel;
    std::string lastAlgorithm;

    void create_process(const std::vector<std::string>& args);
    void list_processes();
    void terminate_process(const std::vector<std::string>& args);
    void block_process(const std::vector<std::string>& args);
    void unblock_process(const std::vector<std::string>& args);
    void remove_process(const std::vector<std::string>& args);

    // Timer and step simulation commands
    void handle_tick(const std::vector<std::string>& args);
    void handle_timer_config(const std::vector<std::string>& args);
    void handle_sim(const std::vector<std::string>& args);
    void handle_step(const std::vector<std::string>& args);

    // Scheduling commands
    void runFCFS();
    void runSJF();
    void runSRTF();
    void runRoundRobin(const std::vector<std::string>& args);
    void runPriority();
    void compareAlgorithms();

    void result();
    void show_gantt();
    void show_context_switches();
    void help();
    void clear_screen();
    void reset();

    void execute_command(const std::string& inputLine);
    std::vector<std::string> tokenize(const std::string& str);

public:
    Shell();
    void start();
};

#endif
