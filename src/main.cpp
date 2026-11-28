#include "../include/MainWindow.h"
#include <iostream>

#if defined(_WIN32)
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;

    // Enable visual styles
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

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    return WinMain(GetModuleHandle(NULL), NULL, GetCommandLineA(), SW_SHOWDEFAULT);
}
