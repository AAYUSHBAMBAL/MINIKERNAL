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
)
