cmake_minimum_required(VERSION 3.14)
project(Lab6_Dijkstra_App LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(app_main 
    src/Dijkstra.cpp 
    src/Graph.cpp 
    src/main.cpp
)

add_subdirectory(test)