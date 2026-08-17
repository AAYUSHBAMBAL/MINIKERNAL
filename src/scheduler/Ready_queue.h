#ifndef READY_QUEUE_H
#define READY_QUEUE_H

#include <iostream>
#include <queue>
#include "../process/process.h"

class Ready_queue
{
private:
    std::queue<process> ready_queue;

public:
    void addprocess(const process& p);
    process getNextProcess();
    bool isEmpty() const;
    void display() const;
    int size() const;
};

#endif
