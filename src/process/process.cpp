#include <iostream>
#include "process.h"
using namespace std;

process::process(int id, int arrival, int burst, int priority)
{
   pid = id;
   Arrival_time = arrival;
   Burst_time = burst;
   Remaining_time = burst;
   this->priority = priority;
   state = Process_State::READY;

   Start_time = -1;
   End_time = -1;
   Waiting_time = 0;
   Turnaround_time = 0;
   Response_time = -1;
}
