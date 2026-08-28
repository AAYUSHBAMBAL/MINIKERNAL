#ifndef TIMER_H
#define TIMER_H

class Timer
{
private:
    // Current simulated clock tick
    int currentTick;

    // Number of ticks allowed before the timer generates an interrupt
    int interruptInterval;

    // Number of ticks since the last interrupt
    int ticksSinceInterrupt;

public:
    // Constructor
    Timer(int interval = 1);

    // Advance the simulated clock by one tick
    void tick();

    // Check whether the timer interrupt has fired
    bool interruptTriggered() const;

    // Reset the interrupt counter
    void resetInterrupt();

    // Get the current simulated time
    int getCurrentTick() const;

    // Get the configured interrupt interval
    int getInterruptInterval() const;

    // Change the interrupt interval
    void setInterruptInterval(int interval);

    // Reset the entire timer
    void reset();
};

#endif
