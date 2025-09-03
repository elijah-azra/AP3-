cmake_minimum_required(VERSION 3.28)
project(ap_3_dijkstra_s_algoritme_elijah_azra)

set(CMAKE_CXX_STANDARD 17)

add_library(DijkstraLib 
        src/station.cpp
        src/step.cpp
        src/graph.cpp
        src/general.cpp
        src/data_structures.cpp
)

target_include_directories(DijkstraLib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(DijkstraAPP main.cpp)
target_link_libraries(DijkstraAPP PRIVATE DijkstraLib)

add_executable(stationTest tests/stationTest.cpp)
target_link_libraries(stationTest PRIVATE DijkstraLib)

add_executable(stepTest tests/stepTest.cpp)
target_link_libraries(stepTest PRIVATE DijkstraLib)

add_executable(minHeapTest tests/minHeapTest.cpp)
target_link_libraries(minHeapTest PRIVATE DijkstraLib)

add_executable(graphTest tests/graphTest.cpp)
target_link_libraries(graphTest PRIVATE DijkstraLib)

add_executable(generalTest tests/generalTest.cpp)
target_link_libraries(generalTest PRIVATE DijkstraLib)

add_executable(stepgenTest tests/stepgenTest.cpp)
target_link_libraries(stepgenTest PRIVATE DijkstraLib)