cmake_minimum_required(VERSION 3.14)
project(DijkstraLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(dijkstra_app 
    src/main.cpp 
    src/Graph.cpp 
    src/Dijkstra.cpp
)

add_subdirectory(test)