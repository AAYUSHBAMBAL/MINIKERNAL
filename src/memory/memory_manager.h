#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include <iostream>
#include <vector>
#include <string>
#include "memory_Block.h"

enum class AllocationStrategy {
    FIRST_FIT,
    BEST_FIT,
    WORST_FIT
};

class MemoryManager {
private:
    int totalMemory;
    std::vector<MemoryBlock> blocks;

    // Internal helper to coalesce contiguous free blocks
    void coalesce();

public:
    // Constructor
    explicit MemoryManager(int memorySize = 100);

    // Initialization & Reset
    void initializeMemory();
    void reset();

    // Allocation & Deallocation
    bool allocate(int pid, int size, AllocationStrategy strategy = AllocationStrategy::FIRST_FIT);
    bool allocateFirstFit(int pid, int size);
    bool allocateBestFit(int pid, int size);
    bool allocateWorstFit(int pid, int size);

    bool deallocate(int pid);
    bool deallocateByAddress(int startAddress);

    // Query & Metrics
    int getTotalMemory() const;
    int getFreeMemory() const;
    int getUsedMemory() const;
    int getBlockCount() const;
    int getLargestFreeBlockSize() const;
    int getExternalFragmentation(int requestedSize) const;
    bool hasProcess(int pid) const;
    const std::vector<MemoryBlock>& getBlocks() const;

    // Visualization
    void displayMemory() const;
    void display() const { displayMemory(); } // Compatibility alias
};

// Typedef for backwards compatibility
using Memory_Manager = MemoryManager;

#endif // MEMORY_MANAGER_H