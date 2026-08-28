#include "timer.h"

Timer::Timer(int interval)
{
    currentTick = 0;
    ticksSinceInterrupt = 0;

    if (interval <= 0)
    {
        interruptInterval = 1;
    }
    else
    {
        interruptInterval = interval;
    }
}

void Timer::tick()
{
    currentTick++;
    ticksSinceInterrupt++;
}

bool Timer::interruptTriggered() const
{
    return ticksSinceInterrupt >= interruptInterval;
}

void Timer::resetInterrupt()
{
    ticksSinceInterrupt = 0;
}

int Timer::getCurrentTick() const
{
    return currentTick;
}

int Timer::getInterruptInterval() const
{
    return interruptInterval;
}

void Timer::setInterruptInterval(int interval)
{
    if (interval <= 0)
    {
        return;
    }

    interruptInterval = interval;
    ticksSinceInterrupt = 0;
}

void Timer::reset()
{
    currentTick = 0;
    ticksSinceInterrupt = 0;
}