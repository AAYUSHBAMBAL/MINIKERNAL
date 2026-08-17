#include <iostream>
#include <stdexcept>
#include "Ready_queue.h"

void Ready_queue::addprocess(const process& p)
{
    ready_queue.push(p);
}

process Ready_queue::getNextProcess()
{
    if (ready_queue.empty())
    {
        throw std::runtime_error("Ready queue is empty!");
    }
    process p = ready_queue.front();
    ready_queue.pop();
    return p;
}

bool Ready_queue::isEmpty() const
{
    return ready_queue.empty();
}

void Ready_queue::display() const
{
    std::queue<process> temp = ready_queue;
    std::cout << "Ready Queue (Size: " << temp.size() << "): ";
    if (temp.empty())
    {
        std::cout << "[Empty]\n";
        return;
    }
    std::cout << "[ ";
    while (!temp.empty())
    {
        process p = temp.front();
        temp.pop();
        std::cout << "P" << p.getPid() << "(Burst:" << p.getBurst() << ", Prio:" << p.getPriority() << ") ";
    }
    std::cout << "]\n";
}

int Ready_queue::size() const
{
    return ready_queue.size();
}