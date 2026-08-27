#ifndef GANTT_H
#define GANTT_H

#include <vector>
#include "../scheduler/scheduler.h"

class gantt {
public:
    static void display(const std::vector<scheduleResult>& results);
};

#endif
