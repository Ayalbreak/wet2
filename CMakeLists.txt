cmake_minimum_required(VERSION 3.30)
project(DS_wet2_Winter_2026_01)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)
include_directories(tests)

add_executable(DS_wet2_Winter_2026_01
    tests/Dynamic_array.cpp
    tests/Dynamic_array.h
    Huntech26a2.cpp
    Huntech26a2.h
    main26a2.cpp
    wet2util.h
        tests/Hunter.h
        AVL.cpp)
