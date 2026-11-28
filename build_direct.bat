@echo off
echo ========================================================
echo   Building HUE Smart Campus Navigation System (MinGW)
echo ========================================================

REM Add MinGW to PATH if available in default CodeBlocks location
if exist "C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" (
    set "PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%"
)

g++ -std=c++17 -O2 -static -static-libgcc -static-libstdc++ ^
    src/LinkedList.cpp src/Queue.cpp src/Stack.cpp src/Graph.cpp src/Dijkstra.cpp src/CampusData.cpp src/MainWindow.cpp src/main.cpp ^
    -o SmartCampusNavigation.exe ^
    -lgdiplus -lcomctl32 -lmsimg32 -lgdi32 -luser32 -lkernel32 -mwindows

if %ERRORLEVEL% EQU 0 (
    echo [SUCCESS] SmartCampusNavigation.exe built successfully!
) else (
    echo [ERROR] Build failed! Check compiler output above.
    pause
    exit /b %ERRORLEVEL%
)

g++ -std=c++17 -O2 -static -static-libgcc -static-libstdc++ ^
    src/LinkedList.cpp src/Queue.cpp src/Stack.cpp src/Graph.cpp src/Dijkstra.cpp src/CampusData.cpp tests/test_graph.cpp ^
    -o test_graph.exe ^
    -lgdiplus -lcomctl32 -lmsimg32 -lgdi32 -luser32 -lkernel32

if %ERRORLEVEL% EQU 0 (
    echo [SUCCESS] test_graph.exe built successfully!
    echo.
    echo Running automated test suite:
    test_graph.exe
)

echo.
echo ========================================================
echo   Build complete! Run SmartCampusNavigation.exe to start.
echo ========================================================
pause
