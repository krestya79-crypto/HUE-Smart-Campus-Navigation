cmake_minimum_required(VERSION 3.16)
project(SmartCampusNavigation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(CORE_SOURCES
    src/LinkedList.cpp
    src/Queue.cpp
    src/Stack.cpp
    src/Graph.cpp
    src/Dijkstra.cpp
    src/CampusData.cpp
)

set(GUI_SOURCES
    src/MainWindow.cpp
    src/main.cpp
)

# Main Application Executable
add_executable(SmartCampusNavigation WIN32
    ${CORE_SOURCES}
    ${GUI_SOURCES}
)

if (WIN32)
    target_link_libraries(SmartCampusNavigation PRIVATE
        gdiplus
        comctl32
        msimg32
        gdi32
        user32
        kernel32
    )
    if (MINGW)
        target_link_options(SmartCampusNavigation PRIVATE -static -static-libgcc -static-libstdc++)
    endif()
endif()

# Automated Test Suite Executable
add_executable(test_graph
    ${CORE_SOURCES}
    tests/test_graph.cpp
)

if (WIN32)
    target_link_libraries(test_graph PRIVATE
        kernel32
        user32
    )
    if (MINGW)
        target_link_options(test_graph PRIVATE -static -static-libgcc -static-libstdc++)
    endif()
endif()

enable_testing()
add_test(NAME CampusGraphTests COMMAND test_graph)
