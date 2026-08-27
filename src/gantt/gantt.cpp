#include "gantt.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

void gantt::display(const vector<scheduleResult>& results) {
    if (results.empty()) {
        cout << "\nNo scheduling results available for Gantt chart.\n\n";
        return;
    }

    cout << "\n";
    cout << "================================================================================\n";
    cout << "                              CPU GANTT CHART                                   \n";
    cout << "================================================================================\n";

    struct GanttBlock {
        string label;
        int startTime;
        int endTime;
    };

    vector<GanttBlock> blocks;
    int currentTime = 0;

    for (const auto& res : results) {
        if (res.starttime > currentTime) {
            blocks.push_back({"IDLE", currentTime, res.starttime});
        }
        blocks.push_back({"P" + to_string(res.pid), res.starttime, res.endtime});
        currentTime = res.endtime;
    }

    const int colWidth = 10;

    // Top border
    cout << "+";
    for (size_t i = 0; i < blocks.size(); ++i) {
        cout << string(colWidth, '-') << "+";
    }
    cout << "\n";

    // Process blocks
    cout << "|";
    for (const auto& block : blocks) {
        int labelLen = static_cast<int>(block.label.length());
        int padLeft = (colWidth - labelLen) / 2;
        int padRight = colWidth - labelLen - padLeft;
        cout << string(padLeft, ' ') << block.label << string(padRight, ' ') << "|";
    }
    cout << "\n";

    // Bottom border
    cout << "+";
    for (size_t i = 0; i < blocks.size(); ++i) {
        cout << string(colWidth, '-') << "+";
    }
    cout << "\n";

    // Time markers
    cout << left << setw(colWidth + 1) << blocks[0].startTime;
    for (size_t i = 0; i < blocks.size(); ++i) {
        cout << left << setw(colWidth + 1) << blocks[i].endTime;
    }
    cout << "\n";
    cout << "================================================================================\n\n";
}