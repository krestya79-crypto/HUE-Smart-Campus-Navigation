#include "../include/MainWindow.h"
#include <iostream>

using namespace std;

#if defined(_WIN32)
// Windows Subsystem Entry Point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    // Enable modern common controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_WIN95_CLASSES | ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icex);

    MainWindow app;
    if (!app.Initialize(hInstance, SW_SHOWNORMAL)) {
        MessageBoxW(NULL, L"Application initialization failed.", L"HUE Navigation Error", MB_ICONERROR);
        return 1;
    }

    return app.Run();
}
#endif

// Standard Console / Fallback Entry Point
int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    return WinMain(GetModuleHandle(NULL), NULL, GetCommandLineA(), SW_SHOWDEFAULT);
}
