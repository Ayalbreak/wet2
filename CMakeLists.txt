cmake_minimum_required(VERSION 3.30)
project(DS_wet2_Winter_2026_01)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)
include_directories(tests)

add_executable(DS_wet2_Winter_2026_01
    Huntech26a2.cpp
    Huntech26a2.h
        Dynamic_array.h
        Dynamic_array.cpp
        Hunter.h
        hunter.cpp
        AVL.h
        tests.cpp
        wet2util.h
        tests.cpp
        main26a2.cpp
        hunterGroup.h
        hunterGroup.cpp
        SortedGroups.h
        SortedGroups.cpp
)
