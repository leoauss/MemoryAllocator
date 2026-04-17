cmake_minimum_required (VERSION 3.5)
project (memory-allocators LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SOURCES 
    src/Allocator.cpp
    src/LinearAllocator.cpp
    src/PoolAllocator.cpp    
    src/Benchmark.cpp 
    src/main.cpp
)

add_executable(main ${SOURCES})
target_include_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Include)
target_compile_features(main PRIVATE cxx_std_11)
