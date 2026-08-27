#ifndef SCHEDULER_H

#define SCHEDULER_H

#include "../process/process.h"
#include "Ready_queue.h"
#include <iostream>
#include <vector>

using namespace std;

struct scheduleResult {
  int pid;
  int starttime;
  int endtime;
};

class scheduler {
private:
  // all the process created in the vector
  vector<process> processes;
  // processes is pushed in to the queue
  Ready_queue rqueue;
  // current cpu timing
  int time;
  // finished processes are stored here
  vector<scheduleResult> results;

public:
  // constructor
  scheduler();
  // processes are added into scheduler
  void addprocess(const process &p);
  // scheduling of first come first serve is done
  void runFCFS();
  //for sjf
  void runSJF();
  // for shortest remaining job first preemative schedulling
  void runSRTF();
  //for round robin
  void runRoundRobin(int quantum);
  //for priority scheduuling
  void runPriority();
  // reset is done for the scheduling process
  void reset();
  // get cpu current running time
  int get_current_time() const;
  // all the processes present in the scheduler
  const vector<process> &getProcesses() const;
  // all the processes finished
  const vector<scheduleResult> &getResults() const;
  // ready queue is empty or not
  bool isEmpty() const;
  // check if scheduler has a process with specific pid
  bool hasPID(int pid) const;
  // size of the queue
  int size() const;
};

#endif