cmake_minimum_required(VERSION 3.10)
project(MiniKernal)

set(CMAKE_CXX_STANDARD 17) # C++ 17 IS USED FOR UNIQUE PTR AND MAKE UNIQUE FOR PROCESSES
set(CMAKE_CXX_STANDARD_REQUIRED ON) # ENSURES THAT THE CODE WILL ONLY COMPILE IF C++ 17 IS SUPPORTED
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(MiniKERNAL   
        src/main.cpp
        src/kernal/kernal.cpp
        src/process/process.cpp
        src/process/process_table.cpp
        src/process/process_manager.cpp
        src/scheduler/Ready_queue.cpp
        src/scheduler/scheduler.cpp
        src/gantt/gantt.cpp
        src/timer/timer.cpp
        src/shell/shell.cpp
        src/memory/memory_manager.cpp
        src/memory/memory_Block.cpp
        src/vfs/vfs_node.cpp
        src/vfs/vfs_file.cpp
        src/vfs/vfs_dir.cpp
        src/vfs/vfs.cpp
)

add_executable(test_memory
        tests/test_memory.cpp
        src/memory/memory_Block.cpp
        src/memory/memory_manager.cpp
)

add_executable(test_vfs
        tests/test_vfs.cpp
        src/vfs/vfs_node.cpp
        src/vfs/vfs_file.cpp
        src/vfs/vfs_dir.cpp
        src/vfs/vfs.cpp
)
