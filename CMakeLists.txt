cmake_minimum_required(VERSION 3.25)
project(aoc2026 LANGUAGES CXX)

if(NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 20)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

foreach(day RANGE 1 12)
    set(solver_sources "day${day}/solver.cpp")
    if(day EQUAL 11)
        list(APPEND solver_sources "day11/part2_solver.cpp")
    endif()

    add_library(day${day}_solver STATIC ${solver_sources})
    target_include_directories(day${day}_solver PUBLIC "day${day}")

    add_executable(day${day} "day${day}/solution.cpp")
    target_link_libraries(day${day} PRIVATE day${day}_solver)

    if(BUILD_TESTING)
        add_executable(day${day}_tests "day${day}/test_solution.cpp")
        target_link_libraries(day${day}_tests PRIVATE day${day}_solver)
        add_test(NAME day${day} COMMAND day${day}_tests)
    endif()
endforeach()

foreach(day RANGE 1 4)
    add_executable(day${day}_part2 "day${day}/solution_part2.cpp")
    target_link_libraries(day${day}_part2 PRIVATE day${day}_solver)
endforeach()

foreach(day IN ITEMS 6 11)
    add_executable(day${day}_part2 "day${day}/part2.cpp")
    target_link_libraries(day${day}_part2 PRIVATE day${day}_solver)
endforeach()
