#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#define UNICODE
#define _UNICODE

#include <windows.h>
#include <propidl.h>
#include <commctrl.h>
#include <gdiplus.h>
#include <string>
#include <vector>
#include "Graph.h"
#include "Dijkstra.h"

/**
 * @brief Professional Windows GUI for HUE Smart Campus Navigation.
 * Implements high-DPI rendering, GDI+ anti-aliased map and route overlays,
 * start/destination selectors, route metrics, and turn-by-turn guidance.
 */
class MainWindow {
private:
    HWND m_hWnd;
    HINSTANCE m_hInstance;

    // GDI+ tokens
    ULONG_PTR m_gdiplusToken;
    Gdiplus::Bitmap* m_mapImage;
    Gdiplus::Bitmap* m_logoImage;

    // Core Campus Graph and Navigation
    Graph m_campusGraph;
    RouteResult m_currentRoute;
    int m_selectedStartId;
    int m_selectedDestId;
    int m_hoveredNodeId;

    // UI Child Controls
    HWND m_comboStart;
    HWND m_comboDest;
    HWND m_btnFind;
    HWND m_btnReset;
    HWND m_btnSwap;
    HWND m_listInstructions;

    // Layout dimensions
    int m_sidebarWidth;
    RECT m_mapRect;
    double m_mapScale;
    double m_mapOffsetX;
    double m_mapOffsetY;

    // Selectable location IDs for ComboBoxes
    std::vector<int> m_selectableIds;

    // Color Theme
    COLORREF m_colorNavy;
    COLORREF m_colorDarkPanel;
    COLORREF m_colorAccentPurple;
    COLORREF m_colorCyan;
    COLORREF m_colorWhite;
    COLORREF m_colorCardBg;

    HFONT m_fontTitle;
    HFONT m_fontRegular;
    HFONT m_fontBold;

    // Window Procedure
    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);

    // Initialization helpers
    void CreateControls();
    void PopulateLocationCombos();
    void UpdateMapTransform(int clientWidth, int clientHeight);

    // Coordinate conversion
    Gdiplus::PointF MapToScreen(double mapX, double mapY) const;
    void ScreenToMap(int screenX, int screenY, double& mapX, double& mapY) const;
    int FindNodeAtScreenPos(int screenX, int screenY, int hitRadius = 18) const;

    // Drawing helpers
    void Render(HDC hdc, int width, int height);
    void DrawHeader(Gdiplus::Graphics& g, int width);
    void DrawSidebar(Gdiplus::Graphics& g, int width, int height);
    void DrawMap(Gdiplus::Graphics& g);
    void DrawRouteOverlay(Gdiplus::Graphics& g);

public:
    MainWindow();
    ~MainWindow();

    bool Initialize(HINSTANCE hInstance, int nCmdShow);
    int Run();

    void CalculateRoute();
    void ResetRoute();
    void SwapStartAndDest();
    void SelectStart(int nodeId);
    void SelectDest(int nodeId);
};

#endif // MAIN_WINDOW_H
