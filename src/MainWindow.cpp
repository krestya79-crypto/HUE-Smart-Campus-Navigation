#include "../include/MainWindow.h"
#include "../include/CampusData.h"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <iostream>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "msimg32.lib")

// Control IDs
enum ControlId {
    ID_COMBO_START = 101,
    ID_COMBO_DEST,
    ID_BTN_FIND,
    ID_BTN_RESET,
    ID_BTN_SWAP,
    ID_LIST_INSTRUCTIONS
};

static std::wstring ToWide(const std::string& str) {
    if (str.empty()) return L"";
    int size = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstr(size, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstr[0], size);
    return wstr;
}

MainWindow::MainWindow()
    : m_hWnd(NULL),
      m_hInstance(NULL),
      m_gdiplusToken(0),
      m_mapImage(nullptr),
      m_logoImage(nullptr),
      m_campusGraph(100),
      m_selectedStartId(-1),
      m_selectedDestId(-1),
      m_hoveredNodeId(-1),
      m_comboStart(NULL),
      m_comboDest(NULL),
      m_btnFind(NULL),
      m_btnReset(NULL),
      m_btnSwap(NULL),
      m_listInstructions(NULL),
      m_sidebarWidth(380),
      m_mapScale(1.0),
      m_mapOffsetX(0),
      m_mapOffsetY(0) {

    m_mapRect = {0, 0, 0, 0};

    // Navy & Modern Academic Theme Colors
    m_colorNavy = RGB(13, 27, 42);         // #0D1B2A
    m_colorDarkPanel = RGB(27, 38, 59);    // #1B263B
    m_colorCardBg = RGB(33, 47, 69);       // #212F45
    m_colorAccentPurple = RGB(157, 78, 221);// #9D4EDD
    m_colorCyan = RGB(0, 229, 255);        // #00E5FF
    m_colorWhite = RGB(245, 247, 250);

    m_fontTitle = CreateFontW(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                              CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    m_fontRegular = CreateFontW(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    m_fontBold = CreateFontW(14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

    // Initialize GDI+
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);
}

MainWindow::~MainWindow() {
    if (m_mapImage) delete m_mapImage;
    if (m_logoImage) delete m_logoImage;

    if (m_fontTitle) DeleteObject(m_fontTitle);
    if (m_fontRegular) DeleteObject(m_fontRegular);
    if (m_fontBold) DeleteObject(m_fontBold);

    if (m_gdiplusToken) {
        Gdiplus::GdiplusShutdown(m_gdiplusToken);
    }
}

bool MainWindow::Initialize(HINSTANCE hInstance, int nCmdShow) {
    m_hInstance = hInstance;

    // Load graph data
    std::string nodesPath = CampusData::resolveFilePath("data/campus_nodes.csv");
    std::string edgesPath = CampusData::resolveFilePath("data/campus_edges.csv");
    if (!CampusData::loadCampus(m_campusGraph, nodesPath, edgesPath)) {
        MessageBoxW(NULL, L"Failed to load campus graph data files (campus_nodes.csv / campus_edges.csv)!",
                    L"Data Load Error", MB_ICONERROR);
        return false;
    }

    // Load map image
    std::string mapPath = CampusData::resolveFilePath("assets/campus_map.png");
    std::wstring wMapPath = ToWide(mapPath);
    m_mapImage = new Gdiplus::Bitmap(wMapPath.c_str());
    if (m_mapImage->GetLastStatus() != Gdiplus::Ok) {
        // Fallback to local file in current folder
        delete m_mapImage;
        m_mapImage = new Gdiplus::Bitmap(L"Smart Campus Graph Navigation Map.png");
    }

    // Load logo image
    std::string logoPath = CampusData::resolveFilePath("assets/university_logo.png");
    std::wstring wLogoPath = ToWide(logoPath);
    m_logoImage = new Gdiplus::Bitmap(wLogoPath.c_str());

    // Register Window Class
    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainWindow::WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = L"HUESmartCampusNavWindowClass";

    if (!RegisterClassExW(&wc)) {
        return false;
    }

    // Window size: 1400 x 860 centered
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int winW = (screenW > 1440) ? 1400 : (screenW - 60);
    int winH = (screenH > 900) ? 860 : (screenH - 80);
    int posX = (screenW - winW) / 2;
    int posY = (screenH - winH) / 2;

    m_hWnd = CreateWindowExW(
        WS_EX_APPWINDOW,
        wc.lpszClassName,
        L"Smart Campus Navigation System - Horus University (HUE)",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        posX, posY, winW, winH,
        NULL, NULL, hInstance, this
    );

    if (!m_hWnd) return false;

    CreateControls();
    PopulateLocationCombos();

    // Default selection: E (Engineering) -> D1 (Dentistry 1) as in official prompt example
    int defaultStart = m_campusGraph.findNodeByCode("E");
    int defaultDest = m_campusGraph.findNodeByCode("D1");
    if (defaultStart != -1) SelectStart(defaultStart);
    if (defaultDest != -1) SelectDest(defaultDest);
    CalculateRoute();

    ShowWindow(m_hWnd, SW_SHOWNORMAL);
    UpdateWindow(m_hWnd);
    SetForegroundWindow(m_hWnd);
    BringWindowToTop(m_hWnd);

    return true;
}

void MainWindow::CreateControls() {
    int ctrlX = 20;
    int ctrlW = m_sidebarWidth - 40;

    // Start Location ComboBox
    m_comboStart = CreateWindowExW(
        0, L"COMBOBOX", L"",
        WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP,
        ctrlX, 155, ctrlW - 40, 300,
        m_hWnd, (HMENU)ID_COMBO_START, m_hInstance, NULL
    );
    SendMessage(m_comboStart, WM_SETFONT, (WPARAM)m_fontRegular, TRUE);

    // Swap Button (⇄)
    m_btnSwap = CreateWindowExW(
        0, L"BUTTON", L"\u21C4",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP,
        ctrlX + ctrlW - 35, 153, 35, 26,
        m_hWnd, (HMENU)ID_BTN_SWAP, m_hInstance, NULL
    );
    SendMessage(m_btnSwap, WM_SETFONT, (WPARAM)m_fontBold, TRUE);

    // Destination Location ComboBox
    m_comboDest = CreateWindowExW(
        0, L"COMBOBOX", L"",
        WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP,
        ctrlX, 215, ctrlW, 300,
        m_hWnd, (HMENU)ID_COMBO_DEST, m_hInstance, NULL
    );
    SendMessage(m_comboDest, WM_SETFONT, (WPARAM)m_fontRegular, TRUE);

    // Find Route Button
    int btnW = (ctrlW - 10) / 2;
    m_btnFind = CreateWindowExW(
        0, L"BUTTON", L"Find Route",
        WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON | WS_TABSTOP,
        ctrlX, 255, btnW, 36,
        m_hWnd, (HMENU)ID_BTN_FIND, m_hInstance, NULL
    );
    SendMessage(m_btnFind, WM_SETFONT, (WPARAM)m_fontBold, TRUE);

    // Reset Button
    m_btnReset = CreateWindowExW(
        0, L"BUTTON", L"Reset Route",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP,
        ctrlX + btnW + 10, 255, btnW, 36,
        m_hWnd, (HMENU)ID_BTN_RESET, m_hInstance, NULL
    );
    SendMessage(m_btnReset, WM_SETFONT, (WPARAM)m_fontBold, TRUE);

    // Instructions ListBox
    m_listInstructions = CreateWindowExW(
        WS_EX_CLIENTEDGE, L"LISTBOX", L"",
        WS_CHILD | WS_VISIBLE | LBS_NOTIFY | WS_VSCROLL | WS_BORDER,
        ctrlX, 420, ctrlW, 350,
        m_hWnd, (HMENU)ID_LIST_INSTRUCTIONS, m_hInstance, NULL
    );
    SendMessage(m_listInstructions, WM_SETFONT, (WPARAM)m_fontRegular, TRUE);
}

void MainWindow::PopulateLocationCombos() {
    m_selectableIds = CampusData::getSelectableLocations(m_campusGraph);

    SendMessage(m_comboStart, CB_RESETCONTENT, 0, 0);
    SendMessage(m_comboDest, CB_RESETCONTENT, 0, 0);

    for (int id : m_selectableIds) {
        const NodeInfo& info = m_campusGraph.getNodeInfo(id);
        std::string label = "[" + info.code + "] " + info.nameEn;
        std::wstring wLabel = ToWide(label);

        LRESULT idxStart = SendMessageW(m_comboStart, CB_ADDSTRING, 0, (LPARAM)wLabel.c_str());
        SendMessage(m_comboStart, CB_SETITEMDATA, idxStart, (LPARAM)id);

        LRESULT idxDest = SendMessageW(m_comboDest, CB_ADDSTRING, 0, (LPARAM)wLabel.c_str());
        SendMessage(m_comboDest, CB_SETITEMDATA, idxDest, (LPARAM)id);
    }
}

void MainWindow::SelectStart(int nodeId) {
    m_selectedStartId = nodeId;
    for (int i = 0; i < (int)m_selectableIds.size(); ++i) {
        if (m_selectableIds[i] == nodeId) {
            SendMessage(m_comboStart, CB_SETCURSEL, i, 0);
            break;
        }
    }
}

void MainWindow::SelectDest(int nodeId) {
    m_selectedDestId = nodeId;
    for (int i = 0; i < (int)m_selectableIds.size(); ++i) {
        if (m_selectableIds[i] == nodeId) {
            SendMessage(m_comboDest, CB_SETCURSEL, i, 0);
            break;
        }
    }
}

void MainWindow::SwapStartAndDest() {
    int temp = m_selectedStartId;
    m_selectedStartId = m_selectedDestId;
    m_selectedDestId = temp;

    SelectStart(m_selectedStartId);
    SelectDest(m_selectedDestId);

    if (m_selectedStartId != -1 && m_selectedDestId != -1) {
        CalculateRoute();
    }
    InvalidateRect(m_hWnd, NULL, FALSE);
}

void MainWindow::CalculateRoute() {
    if (m_selectedStartId == -1 || m_selectedDestId == -1) {
        return;
    }

    m_currentRoute = Dijkstra::findShortestPath(m_campusGraph, m_selectedStartId, m_selectedDestId);

    // Update Instructions ListBox
    SendMessage(m_listInstructions, LB_RESETCONTENT, 0, 0);

    if (!m_currentRoute.found) {
        SendMessageW(m_listInstructions, LB_ADDSTRING, 0, (LPARAM)L"No pedestrian route found between selected points.");
    } else {
        for (const auto& step : m_currentRoute.instructions) {
            std::wstring wStep = ToWide(step);
            SendMessageW(m_listInstructions, LB_ADDSTRING, 0, (LPARAM)wStep.c_str());
        }
    }

    InvalidateRect(m_hWnd, NULL, FALSE);
}

void MainWindow::ResetRoute() {
    m_selectedStartId = -1;
    m_selectedDestId = -1;
    m_currentRoute = RouteResult();

    SendMessage(m_comboStart, CB_SETCURSEL, -1, 0);
    SendMessage(m_comboDest, CB_SETCURSEL, -1, 0);
    SendMessage(m_listInstructions, LB_RESETCONTENT, 0, 0);
    SendMessageW(m_listInstructions, LB_ADDSTRING, 0, (LPARAM)L"Select Start and Destination to compute route.");

    InvalidateRect(m_hWnd, NULL, FALSE);
}

void MainWindow::UpdateMapTransform(int clientWidth, int clientHeight) {
    m_mapRect.left = m_sidebarWidth;
    m_mapRect.top = 0;
    m_mapRect.right = clientWidth;
    m_mapRect.bottom = clientHeight;

    int mapAreaW = clientWidth - m_sidebarWidth;
    int mapAreaH = clientHeight;

    if (!m_mapImage || m_mapImage->GetWidth() == 0 || m_mapImage->GetHeight() == 0) return;

    double imgW = (double)m_mapImage->GetWidth();
    double imgH = (double)m_mapImage->GetHeight();

    double scaleX = (double)mapAreaW / imgW;
    double scaleY = (double)mapAreaH / imgH;
    m_mapScale = (scaleX < scaleY) ? scaleX : scaleY;

    double renderedW = imgW * m_mapScale;
    double renderedH = imgH * m_mapScale;

    m_mapOffsetX = m_sidebarWidth + (mapAreaW - renderedW) / 2.0;
    m_mapOffsetY = (mapAreaH - renderedH) / 2.0;

    // Reposition Instructions ListBox to match window height dynamically
    int ctrlX = 20;
    int ctrlW = m_sidebarWidth - 40;
    int listH = clientHeight - 440;
    if (listH < 150) listH = 150;
    if (m_listInstructions) {
        SetWindowPos(m_listInstructions, NULL, ctrlX, 420, ctrlW, listH, SWP_NOZORDER);
    }
}

Gdiplus::PointF MainWindow::MapToScreen(double mapX, double mapY) const {
    return Gdiplus::PointF(
        (Gdiplus::REAL)(m_mapOffsetX + mapX * m_mapScale),
        (Gdiplus::REAL)(m_mapOffsetY + mapY * m_mapScale)
    );
}

void MainWindow::ScreenToMap(int screenX, int screenY, double& mapX, double& mapY) const {
    mapX = (screenX - m_mapOffsetX) / m_mapScale;
    mapY = (screenY - m_mapOffsetY) / m_mapScale;
}

int MainWindow::FindNodeAtScreenPos(int screenX, int screenY, int hitRadius) const {
    if (screenX < m_sidebarWidth) return -1;

    double hitMapRadius = hitRadius / m_mapScale;
    int closestId = -1;
    double minDistSq = hitMapRadius * hitMapRadius;

    double mapX, mapY;
    ScreenToMap(screenX, screenY, mapX, mapY);

    for (int i = 0; i < m_campusGraph.getCapacity(); ++i) {
        if (m_campusGraph.isValidNode(i)) {
            const NodeInfo& info = m_campusGraph.getNodeInfo(i);
            double dx = info.x - mapX;
            double dy = info.y - mapY;
            double distSq = dx * dx + dy * dy;
            if (distSq < minDistSq) {
                minDistSq = distSq;
                closestId = i;
            }
        }
    }
    return closestId;
}

void MainWindow::Render(HDC hdc, int width, int height) {
    // Create double-buffer memory DC
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBitmap = CreateCompatibleBitmap(hdc, width, height);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(memDC, memBitmap);

    // GDI+ Graphics wrapper with antialiasing
    Gdiplus::Graphics g(memDC);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

    // Clear background
    Gdiplus::SolidBrush bgBrush(Gdiplus::Color(255, 10, 15, 25));
    g.FillRectangle(&bgBrush, 0, 0, width, height);

    // Draw Map & Overlays
    DrawMap(g);
    DrawRouteOverlay(g);

    // Draw Sidebar & Controls background
    DrawSidebar(g, width, height);

    // BitBlt memory DC to screen DC
    BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);

    // Cleanup
    SelectObject(memDC, oldBitmap);
    DeleteObject(memBitmap);
    DeleteDC(memDC);
}

void MainWindow::DrawSidebar(Gdiplus::Graphics& g, int width, int height) {
    (void)width;
    // Sidebar background
    Gdiplus::SolidBrush sideBrush(Gdiplus::Color(255, 20, 28, 45));
    g.FillRectangle(&sideBrush, 0, 0, m_sidebarWidth, height);

    // Subtle divider line
    Gdiplus::Pen divPen(Gdiplus::Color(255, 45, 60, 90), 1.5f);
    g.DrawLine(&divPen, m_sidebarWidth, 0, m_sidebarWidth, height);

    // Header Area: University Title and Logo
    Gdiplus::SolidBrush headerBg(Gdiplus::Color(255, 13, 27, 42));
    g.FillRectangle(&headerBg, 0, 0, m_sidebarWidth, 110);

    // Draw Logo
    if (m_logoImage && m_logoImage->GetLastStatus() == Gdiplus::Ok) {
        g.DrawImage(m_logoImage, 15, 15, 80, 80);
    }

    // Title text
    Gdiplus::FontFamily fontFamily(L"Segoe UI");
    Gdiplus::Font titleFont(&fontFamily, 13, Gdiplus::FontStyleBold, Gdiplus::UnitPoint);
    Gdiplus::Font subFont(&fontFamily, 9, Gdiplus::FontStyleRegular, Gdiplus::UnitPoint);
    Gdiplus::Font labelFont(&fontFamily, 9.5f, Gdiplus::FontStyleBold, Gdiplus::UnitPoint);
    Gdiplus::Font cardFont(&fontFamily, 9, Gdiplus::FontStyleRegular, Gdiplus::UnitPoint);
    Gdiplus::Font cardValFont(&fontFamily, 14, Gdiplus::FontStyleBold, Gdiplus::UnitPoint);

    Gdiplus::SolidBrush whiteBrush(Gdiplus::Color(255, 255, 255, 255));
    Gdiplus::SolidBrush goldBrush(Gdiplus::Color(255, 240, 185, 50));
    Gdiplus::SolidBrush cyanBrush(Gdiplus::Color(255, 0, 229, 255));
    Gdiplus::SolidBrush grayBrush(Gdiplus::Color(255, 180, 195, 215));

    Gdiplus::PointF titlePt(105.0f, 22.0f);
    g.DrawString(L"HORUS UNIVERSITY", -1, &titleFont, titlePt, &goldBrush);

    Gdiplus::PointF subPt(105.0f, 46.0f);
    g.DrawString(L"Smart Campus Navigation", -1, &titleFont, subPt, &whiteBrush);

    Gdiplus::PointF arPt(105.0f, 70.0f);
    g.DrawString(L"جامعة حورس - نظام الملاحة الذكي", -1, &subFont, arPt, &grayBrush);

    // Field Labels
    Gdiplus::PointF startLblPt(20.0f, 132.0f);
    g.DrawString(L"Start Location (نقطة البداية):", -1, &labelFont, startLblPt, &cyanBrush);

    Gdiplus::PointF destLblPt(20.0f, 192.0f);
    g.DrawString(L"Destination (الوجهة):", -1, &labelFont, destLblPt, &goldBrush);

    // Metrics Card Background
    int cardX = 20;
    int cardY = 305;
    int cardW = m_sidebarWidth - 40;
    int cardH = 85;

    Gdiplus::SolidBrush cardBgBrush(Gdiplus::Color(255, 28, 42, 68));
    g.FillRectangle(&cardBgBrush, cardX, cardY, cardW, cardH);

    Gdiplus::Pen cardBorder(Gdiplus::Color(255, 50, 75, 115), 1.0f);
    g.DrawRectangle(&cardBorder, cardX, cardY, cardW, cardH);

    // Metrics Values
    if (m_currentRoute.found) {
        std::wostringstream ssDist, ssTime, ssSteps;
        ssDist << std::fixed << std::setprecision(1) << m_currentRoute.totalDistance << L" m";
        
        // Walking speed ~ 1.2 m/s -> minutes
        double minutes = m_currentRoute.totalDistance / 72.0;
        if (minutes < 1.0) {
            ssTime << L"< 1 min";
        } else {
            ssTime << std::fixed << std::setprecision(1) << minutes << L" min";
        }
        ssSteps << m_currentRoute.pathNodeIds.size() << L" nodes";

        // Distance Column
        g.DrawString(L"DISTANCE", -1, &cardFont, Gdiplus::PointF(cardX + 15.0f, cardY + 12.0f), &grayBrush);
        g.DrawString(ssDist.str().c_str(), -1, &cardValFont, Gdiplus::PointF(cardX + 15.0f, cardY + 32.0f), &cyanBrush);

        // Walking Time Column
        g.DrawString(L"WALK TIME", -1, &cardFont, Gdiplus::PointF(cardX + 130.0f, cardY + 12.0f), &grayBrush);
        g.DrawString(ssTime.str().c_str(), -1, &cardValFont, Gdiplus::PointF(cardX + 130.0f, cardY + 32.0f), &goldBrush);

        // Path Nodes Column
        g.DrawString(L"WAYPOINTS", -1, &cardFont, Gdiplus::PointF(cardX + 240.0f, cardY + 12.0f), &grayBrush);
        g.DrawString(ssSteps.str().c_str(), -1, &cardValFont, Gdiplus::PointF(cardX + 240.0f, cardY + 32.0f), &whiteBrush);
    } else {
        Gdiplus::PointF noRoutePt(cardX + 20.0f, cardY + 32.0f);
        g.DrawString(L"No Active Route Selected", -1, &cardFont, noRoutePt, &grayBrush);
    }

    // Instructions Panel Label
    Gdiplus::PointF instLblPt(20.0f, 400.0f);
    g.DrawString(L"Turn-by-Turn Route Guidance (مسار الرحلة):", -1, &labelFont, instLblPt, &whiteBrush);
}

void MainWindow::DrawMap(Gdiplus::Graphics& g) {
    if (!m_mapImage || m_mapImage->GetLastStatus() != Gdiplus::Ok) return;

    double imgW = (double)m_mapImage->GetWidth();
    double imgH = (double)m_mapImage->GetHeight();

    Gdiplus::RectF destRect(
        (Gdiplus::REAL)m_mapOffsetX,
        (Gdiplus::REAL)m_mapOffsetY,
        (Gdiplus::REAL)(imgW * m_mapScale),
        (Gdiplus::REAL)(imgH * m_mapScale)
    );

    // Draw the actual approved campus map without altering the original image
    g.DrawImage(m_mapImage, destRect, 0, 0, (Gdiplus::REAL)imgW, (Gdiplus::REAL)imgH, Gdiplus::UnitPixel);
}

void MainWindow::DrawRouteOverlay(Gdiplus::Graphics& g) {
    // 1. Draw subtle node indicators for interactive landmarks
    Gdiplus::SolidBrush normalNodeBrush(Gdiplus::Color(160, 0, 180, 216));
    Gdiplus::Pen normalNodePen(Gdiplus::Color(220, 255, 255, 255), 1.5f);

    for (int id : m_selectableIds) {
        const NodeInfo& info = m_campusGraph.getNodeInfo(id);
        Gdiplus::PointF pt = MapToScreen(info.x, info.y);

        float r = 5.0f;
        g.FillEllipse(&normalNodeBrush, pt.X - r, pt.Y - r, r * 2.0f, r * 2.0f);
        g.DrawEllipse(&normalNodePen, pt.X - r, pt.Y - r, r * 2.0f, r * 2.0f);
    }

    // 2. Draw Hover Effect
    if (m_hoveredNodeId != -1 && m_campusGraph.isValidNode(m_hoveredNodeId)) {
        const NodeInfo& hoverInfo = m_campusGraph.getNodeInfo(m_hoveredNodeId);
        Gdiplus::PointF pt = MapToScreen(hoverInfo.x, hoverInfo.y);

        Gdiplus::SolidBrush hoverAura(Gdiplus::Color(100, 255, 215, 0));
        g.FillEllipse(&hoverAura, pt.X - 14.0f, pt.Y - 14.0f, 28.0f, 28.0f);

        Gdiplus::SolidBrush hoverDot(Gdiplus::Color(255, 255, 215, 0));
        g.FillEllipse(&hoverDot, pt.X - 7.0f, pt.Y - 7.0f, 14.0f, 14.0f);

        // Tooltip text
        std::wstring tip = ToWide(hoverInfo.nameEn + " (" + hoverInfo.code + ")");
        Gdiplus::FontFamily ff(L"Segoe UI");
        Gdiplus::Font tipFont(&ff, 10, Gdiplus::FontStyleBold, Gdiplus::UnitPoint);

        Gdiplus::RectF layoutRect;
        g.MeasureString(tip.c_str(), -1, &tipFont, Gdiplus::PointF(0, 0), &layoutRect);

        float boxX = pt.X + 12.0f;
        float boxY = pt.Y - 28.0f;
        float boxW = layoutRect.Width + 16.0f;
        float boxH = layoutRect.Height + 8.0f;

        Gdiplus::SolidBrush tipBg(Gdiplus::Color(230, 15, 23, 42));
        Gdiplus::Pen tipBorder(Gdiplus::Color(255, 240, 185, 50), 1.2f);
        Gdiplus::SolidBrush tipText(Gdiplus::Color(255, 255, 255, 255));

        g.FillRectangle(&tipBg, boxX, boxY, boxW, boxH);
        g.DrawRectangle(&tipBorder, boxX, boxY, boxW, boxH);
        g.DrawString(tip.c_str(), -1, &tipFont, Gdiplus::PointF(boxX + 8.0f, boxY + 4.0f), &tipText);
    }

    // 3. Draw Shortest Path Route
    if (m_currentRoute.found && m_currentRoute.pathNodeIds.size() >= 2) {
        // Glowing route line:
        // Layer 1: Outer glow
        Gdiplus::Pen glowPen(Gdiplus::Color(110, 157, 78, 221), 10.0f);
        glowPen.SetLineJoin(Gdiplus::LineJoinRound);
        glowPen.SetStartCap(Gdiplus::LineCapRound);
        glowPen.SetEndCap(Gdiplus::LineCapRound);

        // Layer 2: Vibrant Cyan Core
        Gdiplus::Pen corePen(Gdiplus::Color(255, 0, 229, 255), 4.5f);
        corePen.SetLineJoin(Gdiplus::LineJoinRound);
        corePen.SetStartCap(Gdiplus::LineCapRound);
        corePen.SetEndCap(Gdiplus::LineCapRound);

        for (size_t i = 0; i + 1 < m_currentRoute.pathNodeIds.size(); ++i) {
            int u = m_currentRoute.pathNodeIds[i];
            int v = m_currentRoute.pathNodeIds[i + 1];

            const NodeInfo& uInfo = m_campusGraph.getNodeInfo(u);
            const NodeInfo& vInfo = m_campusGraph.getNodeInfo(v);

            Gdiplus::PointF ptU = MapToScreen(uInfo.x, uInfo.y);
            Gdiplus::PointF ptV = MapToScreen(vInfo.x, vInfo.y);

            g.DrawLine(&glowPen, ptU.X, ptU.Y, ptV.X, ptV.Y);
            g.DrawLine(&corePen, ptU.X, ptU.Y, ptV.X, ptV.Y);
        }

        // Waypoint Dots along route
        Gdiplus::SolidBrush wpBrush(Gdiplus::Color(255, 255, 255, 255));
        Gdiplus::Pen wpPen(Gdiplus::Color(255, 13, 27, 42), 2.0f);

        for (size_t i = 1; i + 1 < m_currentRoute.pathNodeIds.size(); ++i) {
            int id = m_currentRoute.pathNodeIds[i];
            const NodeInfo& info = m_campusGraph.getNodeInfo(id);
            Gdiplus::PointF pt = MapToScreen(info.x, info.y);

            g.FillEllipse(&wpBrush, pt.X - 5.0f, pt.Y - 5.0f, 10.0f, 10.0f);
            g.DrawEllipse(&wpPen, pt.X - 5.0f, pt.Y - 5.0f, 10.0f, 10.0f);
        }
    }

    // 4. Draw Start Beacon
    if (m_selectedStartId != -1 && m_campusGraph.isValidNode(m_selectedStartId)) {
        const NodeInfo& startInfo = m_campusGraph.getNodeInfo(m_selectedStartId);
        Gdiplus::PointF pt = MapToScreen(startInfo.x, startInfo.y);

        // Outer pulsing aura
        Gdiplus::SolidBrush startAura(Gdiplus::Color(90, 46, 204, 113));
        g.FillEllipse(&startAura, pt.X - 18.0f, pt.Y - 18.0f, 36.0f, 36.0f);

        // Inner solid badge
        Gdiplus::SolidBrush startBrush(Gdiplus::Color(255, 46, 204, 113)); // Emerald green
        Gdiplus::Pen borderPen(Gdiplus::Color(255, 255, 255, 255), 2.5f);
        g.FillEllipse(&startBrush, pt.X - 9.0f, pt.Y - 9.0f, 18.0f, 18.0f);
        g.DrawEllipse(&borderPen, pt.X - 9.0f, pt.Y - 9.0f, 18.0f, 18.0f);

        // Badge Text
        std::wstring label = L"START: " + ToWide(startInfo.code);
        Gdiplus::FontFamily ff(L"Segoe UI");
        Gdiplus::Font lblFont(&ff, 9.5f, Gdiplus::FontStyleBold, Gdiplus::UnitPoint);
        Gdiplus::SolidBrush textBg(Gdiplus::Color(230, 20, 80, 40));
        Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 255, 255, 255));
        Gdiplus::Pen badgeBorder(Gdiplus::Color(255, 46, 204, 113), 1.0f);

        Gdiplus::RectF bound;
        g.MeasureString(label.c_str(), -1, &lblFont, Gdiplus::PointF(0, 0), &bound);

        float bx = pt.X - bound.Width / 2.0f;
        float by = pt.Y - 32.0f;
        g.FillRectangle(&textBg, bx - 4.0f, by - 2.0f, bound.Width + 8.0f, bound.Height + 4.0f);
        g.DrawRectangle(&badgeBorder, bx - 4.0f, by - 2.0f, bound.Width + 8.0f, bound.Height + 4.0f);
        g.DrawString(label.c_str(), -1, &lblFont, Gdiplus::PointF(bx, by), &textBrush);
    }

    // 5. Draw Destination Beacon
    if (m_selectedDestId != -1 && m_campusGraph.isValidNode(m_selectedDestId)) {
        const NodeInfo& destInfo = m_campusGraph.getNodeInfo(m_selectedDestId);
        Gdiplus::PointF pt = MapToScreen(destInfo.x, destInfo.y);

        // Outer aura
        Gdiplus::SolidBrush destAura(Gdiplus::Color(90, 231, 76, 60));
        g.FillEllipse(&destAura, pt.X - 18.0f, pt.Y - 18.0f, 36.0f, 36.0f);

        // Inner solid badge
        Gdiplus::SolidBrush destBrush(Gdiplus::Color(255, 231, 76, 60)); // Crimson
        Gdiplus::Pen borderPen(Gdiplus::Color(255, 255, 255, 255), 2.5f);
        g.FillEllipse(&destBrush, pt.X - 9.0f, pt.Y - 9.0f, 18.0f, 18.0f);
        g.DrawEllipse(&borderPen, pt.X - 9.0f, pt.Y - 9.0f, 18.0f, 18.0f);

        // Badge Text
        std::wstring label = L"DEST: " + ToWide(destInfo.code);
        Gdiplus::FontFamily ff(L"Segoe UI");
        Gdiplus::Font lblFont(&ff, 9.5f, Gdiplus::FontStyleBold, Gdiplus::UnitPoint);
        Gdiplus::SolidBrush textBg(Gdiplus::Color(230, 90, 20, 20));
        Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 255, 255, 255));
        Gdiplus::Pen badgeBorder(Gdiplus::Color(255, 231, 76, 60), 1.0f);

        Gdiplus::RectF bound;
        g.MeasureString(label.c_str(), -1, &lblFont, Gdiplus::PointF(0, 0), &bound);

        float bx = pt.X - bound.Width / 2.0f;
        float by = pt.Y - 32.0f;
        g.FillRectangle(&textBg, bx - 4.0f, by - 2.0f, bound.Width + 8.0f, bound.Height + 4.0f);
        g.DrawRectangle(&badgeBorder, bx - 4.0f, by - 2.0f, bound.Width + 8.0f, bound.Height + 4.0f);
        g.DrawString(label.c_str(), -1, &lblFont, Gdiplus::PointF(bx, by), &textBrush);
    }
}

LRESULT CALLBACK MainWindow::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MainWindow* pThis = nullptr;
    if (msg == WM_NCCREATE) {
        CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
        pThis = (MainWindow*)pCreate->lpCreateParams;
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)pThis);
        pThis->m_hWnd = hWnd;
    } else {
        pThis = (MainWindow*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    }

    if (pThis) {
        return pThis->HandleMessage(msg, wParam, lParam);
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

LRESULT MainWindow::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SIZE: {
            int width = LOWORD(lParam);
            int height = HIWORD(lParam);
            UpdateMapTransform(width, height);
            InvalidateRect(m_hWnd, NULL, FALSE);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1; // Prevent flicker; double-buffered in WM_PAINT

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(m_hWnd, &ps);
            RECT rc;
            GetClientRect(m_hWnd, &rc);
            Render(hdc, rc.right, rc.bottom);
            EndPaint(m_hWnd, &ps);
            return 0;
        }

        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            int wmEvent = HIWORD(wParam);

            if (wmId == ID_BTN_FIND) {
                CalculateRoute();
                return 0;
            } else if (wmId == ID_BTN_RESET) {
                ResetRoute();
                return 0;
            } else if (wmId == ID_BTN_SWAP) {
                SwapStartAndDest();
                return 0;
            } else if (wmId == ID_COMBO_START && wmEvent == CBN_SELCHANGE) {
                int selIdx = (int)SendMessage(m_comboStart, CB_GETCURSEL, 0, 0);
                if (selIdx >= 0 && selIdx < (int)m_selectableIds.size()) {
                    m_selectedStartId = m_selectableIds[selIdx];
                    if (m_selectedDestId != -1) {
                        CalculateRoute();
                    } else {
                        InvalidateRect(m_hWnd, NULL, FALSE);
                    }
                }
                return 0;
            } else if (wmId == ID_COMBO_DEST && wmEvent == CBN_SELCHANGE) {
                int selIdx = (int)SendMessage(m_comboDest, CB_GETCURSEL, 0, 0);
                if (selIdx >= 0 && selIdx < (int)m_selectableIds.size()) {
                    m_selectedDestId = m_selectableIds[selIdx];
                    if (m_selectedStartId != -1) {
                        CalculateRoute();
                    } else {
                        InvalidateRect(m_hWnd, NULL, FALSE);
                    }
                }
                return 0;
            }
            break;
        }

        case WM_MOUSEMOVE: {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);

            int hitId = FindNodeAtScreenPos(x, y);
            if (hitId != m_hoveredNodeId) {
                m_hoveredNodeId = hitId;
                InvalidateRect(m_hWnd, NULL, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONDOWN: {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);

            int clickedId = FindNodeAtScreenPos(x, y);
            if (clickedId != -1) {
                // If start is empty, set start; else if dest is empty, set dest; else reset start
                if (m_selectedStartId == -1) {
                    SelectStart(clickedId);
                } else if (m_selectedDestId == -1 && clickedId != m_selectedStartId) {
                    SelectDest(clickedId);
                    CalculateRoute();
                } else {
                    SelectStart(clickedId);
                    m_selectedDestId = -1;
                    m_currentRoute = RouteResult();
                    SendMessage(m_comboDest, CB_SETCURSEL, -1, 0);
                }
                InvalidateRect(m_hWnd, NULL, FALSE);
            }
            return 0;
        }

        case WM_RBUTTONDOWN: {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);

            int clickedId = FindNodeAtScreenPos(x, y);
            if (clickedId != -1) {
                SelectDest(clickedId);
                if (m_selectedStartId != -1) {
                    CalculateRoute();
                }
                InvalidateRect(m_hWnd, NULL, FALSE);
            }
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(m_hWnd, msg, wParam, lParam);
}

int MainWindow::Run() {
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
