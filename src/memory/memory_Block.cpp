#include "memory_Block.h"

MemoryBlock::MemoryBlock(int start, int blockSize, bool isFreeBlock, int processId)
    : startAddress(start), size(blockSize), freeStatus(isFreeBlock), pid(processId) {}

int MemoryBlock::getStartAddress() const {
    return startAddress;
}

int MemoryBlock::getSize() const {
    return size;
}

bool MemoryBlock::isFree() const {
    return freeStatus;
}

int MemoryBlock::getPid() const {
    return pid;
}

void MemoryBlock::setStartAddress(int start) {
    startAddress = start;
}

void MemoryBlock::setSize(int blockSize) {
    size = blockSize;
}

void MemoryBlock::setIsFree(bool isFreeBlock) {
    freeStatus = isFreeBlock;
}

void MemoryBlock::setPid(int processId) {
    pid = processId;
}