#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include "kernal/kernal.h"
#include "process/process.h"
#include "scheduler/scheduler.h"

struct TestCaseResult {
    std::string testName;
    std::string processList;
    std::string executionOrder;
    int totalTime;
    double avgWT;
    double avgTAT;
    double avgRT;
    bool passed;
};

TestCaseResult runTestCase(const std::string& name, const std::string& processStr, const std::vector<process>& inputProcesses, int expectedTime, double expectedWT, double expectedTAT, double expectedRT, const std::string& expectedOrder)
{
    scheduler cpuScheduler;
    for (const auto& p : inputProcesses) {
        cpuScheduler.addprocess(p);
    }

    cpuScheduler.runFCFS();

    int totalTime = cpuScheduler.get_current_time();
    double totalWT = 0, totalTAT = 0, totalRT = 0;
    int numProcs = cpuScheduler.size();
    std::string orderStr = "";

    const auto& results = cpuScheduler.getResults();
    for (size_t i = 0; i < results.size(); ++i) {
        orderStr += "P" + std::to_string(results[i].pid);
        if (i + 1 < results.size()) orderStr += "->";
    }
    if (orderStr.empty()) orderStr = "None";

    for (const auto& proc : cpuScheduler.getProcesses()) {
        totalWT += proc.getWaitingTime();
        totalTAT += proc.getTurnaroundTime();
        totalRT += proc.getResponseTime();
    }

    double avgWT = numProcs > 0 ? (totalWT / numProcs) : 0.0;
    double avgTAT = numProcs > 0 ? (totalTAT / numProcs) : 0.0;
    double avgRT = numProcs > 0 ? (totalRT / numProcs) : 0.0;

    bool passed = (totalTime == expectedTime) &&
                  (std::abs(avgWT - expectedWT) < 0.05) &&
                  (std::abs(avgTAT - expectedTAT) < 0.05) &&
                  (std::abs(avgRT - expectedRT) < 0.05) &&
                  (orderStr == expectedOrder);

    return { name, processStr, orderStr, totalTime, avgWT, avgTAT, avgRT, passed };
}

int main()
{
    std::cout << "=================================================================================\n";
    std::cout << "               MiniKernel - FCFS Edge Cases Test Checklist Suite                 \n";
    std::cout << "=================================================================================\n\n";

    std::cout << "[+] Kernel Status: ";
    kernal();
    std::cout << "\n\n";

    std::vector<TestCaseResult> testResults;

    // 1. Idle CPU: P1(3,5) -> Expected: Order P1, Total Time 8, Avg WT 0.00, Avg TAT 5.00, Avg RT 0.00
    testResults.push_back(runTestCase(
        "Idle CPU", "P1(3,5)", 
        { process(1, 3, 5) }, 
        8, 0.0, 5.0, 0.0, "P1"
    ));

    // 2. Equal Arrival: P1(0,5), P2(0,3), P3(0,2) -> Expected: P1->P2->P3, Time 10, WT 4.33, TAT 7.67, RT 4.33
    testResults.push_back(runTestCase(
        "Equal Arrival", "P1(0,5), P2(0,3), P3(0,2)", 
        { process(1, 0, 5), process(2, 0, 3), process(3, 0, 2) }, 
        10, 4.33, 7.67, 4.33, "P1->P2->P3"
    ));

    // 3. Single: P1(0,7) -> Expected: P1, Time 7, WT 0.00, TAT 7.00, RT 0.00
    testResults.push_back(runTestCase(
        "Single", "P1(0,7)", 
        { process(1, 0, 7) }, 
        7, 0.0, 7.0, 0.0, "P1"
    ));

    // 4. During Execution: P1(0,10), P2(2,3), P3(4,2) -> Expected: P1->P2->P3, Time 15, WT 5.67, TAT 10.67, RT 5.67
    testResults.push_back(runTestCase(
        "During Execution", "P1(0,10), P2(2,3), P3(4,2)", 
        { process(1, 0, 10), process(2, 2, 3), process(3, 4, 2) }, 
        15, 5.67, 10.67, 5.67, "P1->P2->P3"
    ));

    // 5. Empty: None -> Expected: None, Time 0, WT 0.00, TAT 0.00, RT 0.00
    testResults.push_back(runTestCase(
        "Empty", "None", 
        {}, 
        0, 0.0, 0.0, 0.0, "None"
    ));

    // Print Compact Test Summary Table
    std::cout << "====================================================================================================\n";
    std::cout << "                                  COMPACT FCFS TEST CHECKLIST MATRIX                                 \n";
    std::cout << "====================================================================================================\n";
    std::cout << std::left 
              << std::setw(18) << "Test"
              << std::setw(28) << "Processes"
              << std::setw(16) << "Order"
              << std::setw(12) << "Total Time"
              << std::setw(10) << "Avg WT"
              << std::setw(10) << "Avg TAT"
              << std::setw(10) << "Avg RT"
              << std::setw(8)  << "Status" << "\n";
    std::cout << "----------------------------------------------------------------------------------------------------\n";

    std::cout << std::fixed << std::setprecision(2);
    int passedCount = 0;

    for (const auto& res : testResults)
    {
        if (res.passed) passedCount++;

        std::cout << std::left 
                  << std::setw(18) << res.testName
                  << std::setw(28) << res.processList
                  << std::setw(16) << res.executionOrder
                  << std::setw(12) << res.totalTime
                  << std::setw(10) << res.avgWT
                  << std::setw(10) << res.avgTAT
                  << std::setw(10) << res.avgRT
                  << std::setw(8)  << (res.passed ? "[PASS]" : "[FAIL]") << "\n";
    }
    std::cout << "====================================================================================================\n";
    std::cout << " Final Summary: " << passedCount << " / " << testResults.size() << " Test Cases Passed!\n";
    std::cout << "====================================================================================================\n";

    return 0;
}