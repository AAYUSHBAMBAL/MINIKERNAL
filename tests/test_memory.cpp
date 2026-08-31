#include <iostream>
#include <cassert>
#include <vector>
#include "../src/memory/memory_manager.h"

void printPass(const std::string& testName) {
    std::cout << "[PASS] " << testName << "\n";
}

void test_initial_state() {
    MemoryManager mem(100);
    assert(mem.getTotalMemory() == 100);
    assert(mem.getFreeMemory() == 100);
    assert(mem.getUsedMemory() == 0);
    assert(mem.getBlockCount() == 1);
    assert(mem.getBlocks()[0].getStartAddress() == 0);
    assert(mem.getBlocks()[0].getSize() == 100);
    assert(mem.getBlocks()[0].isFree() == true);
    assert(mem.getBlocks()[0].getPid() == -1);
    printPass("Test 1: Initial State & Single Free Block");
}

void test_exact_fit_allocation() {
    MemoryManager mem(100);
    bool ok = mem.allocate(1, 100, AllocationStrategy::FIRST_FIT);
    assert(ok == true);
    assert(mem.getBlockCount() == 1);
    assert(mem.getFreeMemory() == 0);
    assert(mem.getUsedMemory() == 100);
    assert(mem.getBlocks()[0].isFree() == false);
    assert(mem.getBlocks()[0].getPid() == 1);
    assert(mem.getBlocks()[0].getSize() == 100);
    printPass("Test 2: Exact Fit Allocation (No 0-size residual fragment)");
}

void test_splitting() {
    MemoryManager mem(100);
    bool ok = mem.allocate(1, 30, AllocationStrategy::FIRST_FIT);
    assert(ok == true);
    assert(mem.getBlockCount() == 2);
    assert(mem.getUsedMemory() == 30);
    assert(mem.getFreeMemory() == 70);

    // Block 0: [0 - 30) Allocated to PID 1
    assert(mem.getBlocks()[0].getStartAddress() == 0);
    assert(mem.getBlocks()[0].getSize() == 30);
    assert(mem.getBlocks()[0].isFree() == false);
    assert(mem.getBlocks()[0].getPid() == 1);

    // Block 1: [30 - 100) Free
    assert(mem.getBlocks()[1].getStartAddress() == 30);
    assert(mem.getBlocks()[1].getSize() == 70);
    assert(mem.getBlocks()[1].isFree() == true);
    assert(mem.getBlocks()[1].getPid() == -1);

    // Allocate another block
    ok = mem.allocate(2, 20, AllocationStrategy::FIRST_FIT);
    assert(ok == true);
    assert(mem.getBlockCount() == 3);
    assert(mem.getUsedMemory() == 50);
    assert(mem.getFreeMemory() == 50);

    // Block 1: [30 - 50) Allocated to PID 2
    assert(mem.getBlocks()[1].getStartAddress() == 30);
    assert(mem.getBlocks()[1].getSize() == 20);
    assert(mem.getBlocks()[1].getPid() == 2);

    // Block 2: [50 - 100) Free
    assert(mem.getBlocks()[2].getStartAddress() == 50);
    assert(mem.getBlocks()[2].getSize() == 50);
    assert(mem.getBlocks()[2].isFree() == true);

    printPass("Test 3: Block Splitting with Accurate Boundaries");
}

void test_deallocation_and_coalescing() {
    // Setup layout: P1(20), P2(30), P3(20), P4(30)
    MemoryManager mem(100);
    mem.allocate(1, 20);
    mem.allocate(2, 30);
    mem.allocate(3, 20);
    mem.allocate(4, 30);
    assert(mem.getBlockCount() == 4);
    assert(mem.getFreeMemory() == 0);

    // Case A: Free P2 -> [P1(20)][Free(30)][P3(20)][P4(30)] (No merge)
    bool ok = mem.deallocate(2);
    assert(ok == true);
    assert(mem.getBlockCount() == 4);
    assert(mem.getBlocks()[1].isFree() == true);
    assert(mem.getBlocks()[1].getSize() == 30);

    // Case B: Free P1 -> [Free(20)][Free(30)] -> Left merge into [Free(50)][P3(20)][P4(30)]
    ok = mem.deallocate(1);
    assert(ok == true);
    assert(mem.getBlockCount() == 3);
    assert(mem.getBlocks()[0].isFree() == true);
    assert(mem.getBlocks()[0].getStartAddress() == 0);
    assert(mem.getBlocks()[0].getSize() == 50);

    // Case C: Free P4 -> [Free(50)][P3(20)][Free(30)] (Right edge free)
    ok = mem.deallocate(4);
    assert(ok == true);
    assert(mem.getBlockCount() == 3);
    assert(mem.getBlocks()[2].isFree() == true);
    assert(mem.getBlocks()[2].getSize() == 30);

    // Case D: Free P3 -> 3-way merge! [Free(50)] + [P3(20)] + [Free(30)] -> [Free(100)]
    ok = mem.deallocate(3);
    assert(ok == true);
    assert(mem.getBlockCount() == 1);
    assert(mem.getBlocks()[0].isFree() == true);
    assert(mem.getBlocks()[0].getStartAddress() == 0);
    assert(mem.getBlocks()[0].getSize() == 100);
    assert(mem.getFreeMemory() == 100);

    printPass("Test 4: Deallocation & Coalescing (Left, Right, and 3-Way Merge)");
}

void test_strategies_first_best_worst_fit() {
    // We create memory layout: [Free 20] [P1 10] [Free 50] [P2 10] [Free 30]
    auto setupLayout = []() -> MemoryManager {
        MemoryManager mem(120);
        mem.allocate(10, 20); // index 0: 20
        mem.allocate(1, 10);  // index 1: 10
        mem.allocate(20, 50); // index 2: 50
        mem.allocate(2, 10);  // index 3: 10
        mem.allocate(30, 30); // index 4: 30
        // Now free the holes (P10, P20, P30)
        mem.deallocate(10);
        mem.deallocate(20);
        mem.deallocate(30);
        // Holes available: [0..20: size 20], [30..80: size 50], [90..120: size 30]
        return mem;
    };

    // 1. First Fit for size 15 should pick Hole 1 (size 20, at address 0)
    {
        MemoryManager mem = setupLayout();
        bool ok = mem.allocate(99, 15, AllocationStrategy::FIRST_FIT);
        assert(ok == true);
        assert(mem.getBlocks()[0].getPid() == 99);
        assert(mem.getBlocks()[0].getStartAddress() == 0);
        assert(mem.getBlocks()[0].getSize() == 15);
    }

    // 2. Best Fit for size 15 should pick Hole 1 (size 20, smallest slack: 20-15=5 vs 30-15=15 vs 50-15=35)
    {
        MemoryManager mem = setupLayout();
        // Request size 25:
        // Hole 1 (20) too small
        // Hole 2 (50) slack = 25
        // Hole 3 (30) slack = 5 -> Best Fit must pick Hole 3 at address 90
        bool ok = mem.allocate(99, 25, AllocationStrategy::BEST_FIT);
        assert(ok == true);
        const auto& blocks = mem.getBlocks();
        // find block with PID 99
        bool found = false;
        for (const auto& b : blocks) {
            if (b.getPid() == 99) {
                assert(b.getStartAddress() == 90);
                assert(b.getSize() == 25);
                found = true;
                break;
            }
        }
        assert(found);
    }

    // 3. Worst Fit for size 15 should pick Hole 2 (size 50, largest slack: 50-15=35) at address 30
    {
        MemoryManager mem = setupLayout();
        bool ok = mem.allocate(99, 15, AllocationStrategy::WORST_FIT);
        assert(ok == true);
        const auto& blocks = mem.getBlocks();
        bool found = false;
        for (const auto& b : blocks) {
            if (b.getPid() == 99) {
                assert(b.getStartAddress() == 30);
                assert(b.getSize() == 15);
                found = true;
                break;
            }
        }
        assert(found);
    }

    printPass("Test 5: Strategy Allocation Comparison (First Fit vs Best Fit vs Worst Fit)");
}

void test_edge_cases() {
    MemoryManager mem(100);

    // Edge Case 1: Negative / zero size allocation
    assert(mem.allocate(1, 0) == false);
    assert(mem.allocate(1, -10) == false);

    // Edge Case 2: Negative PID
    assert(mem.allocate(-1, 20) == false);

    // Edge Case 3: Requesting size > total memory
    assert(mem.allocate(1, 150) == false);

    // Edge Case 4: Deallocating non-existent PID
    assert(mem.deallocate(999) == false);

    // Edge Case 5: Double deallocation
    mem.allocate(1, 50);
    assert(mem.deallocate(1) == true);
    assert(mem.deallocate(1) == false);

    // Edge Case 6: Zero capacity memory manager
    MemoryManager zeroMem(0);
    assert(zeroMem.getTotalMemory() == 0);
    assert(zeroMem.allocate(1, 10) == false);

    // Edge Case 7: Fragmentation prevents large contiguous allocation
    // Create holes: P1(30), P2(20), P3(30), P4(20) -> Free P1 & P3 -> 60 units free, but max contiguous is 30
    MemoryManager fragMem(100);
    fragMem.allocate(1, 30);
    fragMem.allocate(2, 20);
    fragMem.allocate(3, 30);
    fragMem.allocate(4, 20);
    fragMem.deallocate(1);
    fragMem.deallocate(3);
    assert(fragMem.getFreeMemory() == 60);
    assert(fragMem.getLargestFreeBlockSize() == 30);
    // Requesting 40 should fail because no contiguous chunk is >= 40
    assert(fragMem.allocate(5, 40) == false);
    // External fragmentation should report 60
    assert(fragMem.getExternalFragmentation(40) == 60);

    printPass("Test 6: All Edge Cases Handled (Zero/Negative sizes, OOM, Double Free, External Fragmentation)");
}

int main() {
    std::cout << "\n====================================================\n";
    std::cout << "       MiniKERNAL V2 Memory Manager Unit Tests      \n";
    std::cout << "====================================================\n\n";

    test_initial_state();
    test_exact_fit_allocation();
    test_splitting();
    test_deallocation_and_coalescing();
    test_strategies_first_best_worst_fit();
    test_edge_cases();

    std::cout << "\n>>> ALL MEMORY & EDGE CASE TESTS PASSED! <<<\n\n";

    // Demo display
    MemoryManager demoMem(100);
    demoMem.allocate(1, 25);
    demoMem.allocate(2, 35);
    demoMem.allocate(3, 20);
    demoMem.deallocate(2);
    demoMem.displayMemory();

    return 0;
}
