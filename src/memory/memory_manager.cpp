#include "memory_manager.h"
#include <iostream>
#include <iomanip>
#include <climits>

MemoryManager::MemoryManager(int memorySize) {
    if (memorySize <= 0) {
        totalMemory = 0;
    } else {
        totalMemory = memorySize;
    }
    initializeMemory();
}

void MemoryManager::initializeMemory() {
    blocks.clear();
    if (totalMemory > 0) {
        blocks.emplace_back(0, totalMemory, true, -1);
    }
}

void MemoryManager::reset() {
    initializeMemory();
}

void MemoryManager::coalesce() {
    if (blocks.empty()) return;

    for (size_t i = 0; i + 1 < blocks.size(); ) {
        if (blocks[i].isFree() && blocks[i + 1].isFree()) {
            // Merge block i and block i+1
            blocks[i].setSize(blocks[i].getSize() + blocks[i + 1].getSize());
            blocks.erase(blocks.begin() + i + 1);
        } else {
            ++i;
        }
    }
}

bool MemoryManager::allocate(int pid, int size, AllocationStrategy strategy) {
    if (size <= 0 || pid < 0 || totalMemory <= 0) {
        return false;
    }

    int bestIndex = -1;

    switch (strategy) {
        case AllocationStrategy::FIRST_FIT: {
            for (size_t i = 0; i < blocks.size(); ++i) {
                if (blocks[i].isFree() && blocks[i].getSize() >= size) {
                    bestIndex = static_cast<int>(i);
                    break;
                }
            }
            break;
        }

        case AllocationStrategy::BEST_FIT: {
            int minSlack = INT_MAX;
            for (size_t i = 0; i < blocks.size(); ++i) {
                if (blocks[i].isFree() && blocks[i].getSize() >= size) {
                    int slack = blocks[i].getSize() - size;
                    if (slack < minSlack) {
                        minSlack = slack;
                        bestIndex = static_cast<int>(i);
                    }
                }
            }
            break;
        }

        case AllocationStrategy::WORST_FIT: {
            int maxSlack = -1;
            for (size_t i = 0; i < blocks.size(); ++i) {
                if (blocks[i].isFree() && blocks[i].getSize() >= size) {
                    int slack = blocks[i].getSize() - size;
                    if (slack > maxSlack) {
                        maxSlack = slack;
                        bestIndex = static_cast<int>(i);
                    }
                }
            }
            break;
        }
    }

    if (bestIndex == -1) {
        return false; // No suitable hole found (Out of Memory or Fragmentation)
    }

    int start = blocks[bestIndex].getStartAddress();
    int originalSize = blocks[bestIndex].getSize();

    if (originalSize == size) {
        // Exact fit - no split needed
        blocks[bestIndex].setIsFree(false);
        blocks[bestIndex].setPid(pid);
    } else {
        // Split block into allocated part and remainder free block
        blocks[bestIndex].setSize(size);
        blocks[bestIndex].setIsFree(false);
        blocks[bestIndex].setPid(pid);

        MemoryBlock remainder(start + size, originalSize - size, true, -1);
        blocks.insert(blocks.begin() + bestIndex + 1, remainder);
    }

    return true;
}

bool MemoryManager::allocateFirstFit(int pid, int size) {
    return allocate(pid, size, AllocationStrategy::FIRST_FIT);
}

bool MemoryManager::allocateBestFit(int pid, int size) {
    return allocate(pid, size, AllocationStrategy::BEST_FIT);
}

bool MemoryManager::allocateWorstFit(int pid, int size) {
    return allocate(pid, size, AllocationStrategy::WORST_FIT);
}

bool MemoryManager::deallocate(int pid) {
    if (pid < 0) return false;

    bool found = false;
    for (auto& block : blocks) {
        if (!block.isFree() && block.getPid() == pid) {
            block.setIsFree(true);
            block.setPid(-1);
            found = true;
        }
    }

    if (found) {
        coalesce();
        return true;
    }
    return false;
}

bool MemoryManager::deallocateByAddress(int startAddress) {
    for (auto& block : blocks) {
        if (block.getStartAddress() == startAddress && !block.isFree()) {
            block.setIsFree(true);
            block.setPid(-1);
            coalesce();
            return true;
        }
    }
    return false;
}

int MemoryManager::getTotalMemory() const {
    return totalMemory;
}

int MemoryManager::getFreeMemory() const {
    int freeMem = 0;
    for (const auto& block : blocks) {
        if (block.isFree()) {
            freeMem += block.getSize();
        }
    }
    return freeMem;
}

int MemoryManager::getUsedMemory() const {
    return totalMemory - getFreeMemory();
}

int MemoryManager::getBlockCount() const {
    return static_cast<int>(blocks.size());
}

int MemoryManager::getLargestFreeBlockSize() const {
    int largest = 0;
    for (const auto& block : blocks) {
        if (block.isFree() && block.getSize() > largest) {
            largest = block.getSize();
        }
    }
    return largest;
}

int MemoryManager::getExternalFragmentation(int requestedSize) const {
    int totalFree = getFreeMemory();
    int largestBlock = getLargestFreeBlockSize();
    if (requestedSize > largestBlock && requestedSize <= totalFree) {
        return totalFree;
    }
    return 0;
}

bool MemoryManager::hasProcess(int pid) const {
    for (const auto& block : blocks) {
        if (!block.isFree() && block.getPid() == pid) {
            return true;
        }
    }
    return false;
}

const std::vector<MemoryBlock>& MemoryManager::getBlocks() const {
    return blocks;
}

void MemoryManager::displayMemory() const {
    std::cout << "\n======================================================================\n";
    std::cout << "                        PHYSICAL MEMORY STATUS                        \n";
    std::cout << "======================================================================\n";
    std::cout << "Total Memory : " << totalMemory << " units | "
              << "Used: " << getUsedMemory() << " units | "
              << "Free: " << getFreeMemory() << " units\n";
    std::cout << "Total Blocks : " << blocks.size() << " | "
              << "Largest Free Contiguous Block: " << getLargestFreeBlockSize() << " units\n";
    std::cout << "----------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(8)  << "Block #"
              << std::setw(18) << "Address Range"
              << std::setw(12) << "Size"
              << std::setw(12) << "Status"
              << "Owner\n";
    std::cout << "----------------------------------------------------------------------\n";

    int index = 0;
    for (const auto& block : blocks) {
        int start = block.getStartAddress();
        int end = start + block.getSize();
        std::string rangeStr = "[" + std::to_string(start) + " - " + std::to_string(end) + ")";

        std::cout << std::left
                  << std::setw(8)  << index++
                  << std::setw(18) << rangeStr
                  << std::setw(12) << (std::to_string(block.getSize()) + " units")
                  << std::setw(12) << (block.isFree() ? "FREE" : "ALLOCATED")
                  << (block.isFree() ? "-" : ("PID " + std::to_string(block.getPid())))
                  << "\n";
    }
    std::cout << "======================================================================\n\n";
}