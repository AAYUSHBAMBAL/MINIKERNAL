#ifndef MEMORY_BLOCK_H
#define MEMORY_BLOCK_H

#include <iostream>

class MemoryBlock {
private:
    int startAddress;
    int size;
    bool freeStatus;
    int pid;

public:
    // Constructor
    MemoryBlock(int start = 0, int blockSize = 0, bool isFreeBlock = true, int processId = -1);

    // Getters
    int getStartAddress() const;
    int getSize() const;
    bool isFree() const;
    int getPid() const;

    // Setters
    void setStartAddress(int start);
    void setSize(int blockSize);
    void setIsFree(bool isFreeBlock);
    void setPid(int processId);
};

// Typedef for backwards compatibility
using Memory_Block = MemoryBlock;

#endif // MEMORY_BLOCK_H
