#include <iostream>
#include "process.h"
using namespace std;

process::process(int id, int arrival, int burst, int priority, int parent)
{
   pid = id;
   Arrival_time = arrival;
   Burst_time = burst;
   Remaining_time = burst;
   this->priority = priority;
   parent_pid = parent;
   state = Process_State::NEW;

   Start_time = -1;
   End_time = -1;
   Waiting_time = 0;
   Turnaround_time = 0;
   Response_time = -1;
}
