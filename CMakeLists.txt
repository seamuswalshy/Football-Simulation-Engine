cmake_minimum_required(VERSION 3.16)

project(SimulationEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp
    Engine/Match.cpp
    Simulation/Decision.cpp
    Simulation/Probability.cpp
)

add_executable(SimulationEngine ${SOURCES})

target_include_directories(SimulationEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)