#include <windows.h>
#include <commctrl.h>
#include <string>
#include <stdexcept>
#include <algorithm>
#include "commparts.h"

// error codes: CODE1; available from 5

mainwin::mainwin(HINSTANCE hInstance): hInstance(hInstance), hWnd(NULL), wsPath(std::wstring()) {
}

mainwin::mainwin(HINSTANCE hInstance, std::wstring wsPath): hInstance(hInstance), hWnd(NULL), wsPath(std::wstring(wsPath)){
}

mainwin::mainwin(const mainwin& mw){
    throw std::logic_error("Copy constructing class mainwin is not supported");
}

const mainwin& mainwin::operator=(const mainwin& mw){
    throw std::logic_error("Assigning class mainwin is not supported");
    return *this;
}

mainwin::~mainwin(){

}


void startup::registMainWndCls(HINSTANCE hInstance, const wchar_t *wcClsName){
    WNDCLASSEX wcMain = {};

    wcMain.cbSize = sizeof(WNDCLASSEX); // set this before calling GetClassInfoEx
    wcMain.lpfnWndProc = MainWindowProc;
    wcMain.hInstance = hInstance;
    wcMain.style = CS_DBLCLKS;
    wcMain.lpszClassName = wcClsName;
    wcMain.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wcMain.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN_SML));
    wcMain.hCursor = LoadCursor(NULL, IDC_ARROW); // needs to be null to load standard!

    if (!RegisterClassEx(&wcMain)){
        statechk::errMsgBox(L"1-1", true);
    }

}

// NULL if createwindow fails
HWND mainwin::createWnd(const wchar_t* wndClass){
    // Create the window.
    HWND hWnd_main = NULL;

    hWnd_main = CreateWindowExW(
        0,                                 // Optional window styles.
        wndClass,            // Window class
        statechk::wcAppName, // Window text
        WS_OVERLAPPEDWINDOW,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL,      // Parent window
        LoadMenu(hInstance, MAKEINTRESOURCE(IDN_MNUMAIN)),      // Menu
        hInstance, // Instance handle
        NULL       // Additional application data
    );

    if (hWnd_main == NULL) {return NULL;}
    this->hWnd = hWnd_main;

    return hWnd_main;
}

void mainwin::setupWndLoc(){
    if (!settings::winPosUseDefault){
        int winWidth = std::max(settings::winWidth, GetSystemMetrics(SM_CXMINTRACK));
        int winHeight = std::max(settings::winHeight, GetSystemMetrics(SM_CYMINTRACK));
        int intDiff = statechk::cnvDPI(this->hWnd, 25);
        if (settings::winPosUsed){
            settings::winPosX += intDiff;
            settings::winPosY += intDiff;
        } else {
            settings::winPosUsed = true;
        }

        MoveWindow(this->hWnd, settings::winPosX, settings::winPosY, winWidth, winHeight, FALSE);

        HMONITOR hMon = MonitorFromWindow(this->hWnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(MONITORINFO);
        if (statechk::errMsgChk(GetMonitorInfoW(hMon, &mi), L"1-4", false)){
            if (mi.rcWork.right < settings::winPosX + winWidth){
                settings::winPosX = mi.rcWork.left;
            }
            if (mi.rcWork.bottom < settings::winPosY + winHeight){
                settings::winPosY = mi.rcWork.top;
            }
            MoveWindow(this->hWnd, settings::winPosX, settings::winPosY, winWidth, winHeight, FALSE);
        }

    }

}

int mainwin::setupWnd(int nCmdShow){ // including showing the window
    this->setupWndLoc();
    this->initControl();

    if (!this->wsPath.empty()){
        std::wstring wsTitle = this->wsPath;
        wsTitle.append(L" - ");
        wsTitle.append(statechk::wcAppName);
        SetWindowTextW(this->hWnd, wsTitle.c_str());
    }

    ShowWindow(this->hWnd, nCmdShow); // write ifs for checking errors!!
    if ((nCmdShow == SW_SHOWNORMAL) || (nCmdShow == SW_SHOW) || (nCmdShow == SW_SHOWDEFAULT)){
        if ((!settings::winPosUseDefault) && settings::winMaxim){
            ShowWindow(this->hWnd, SW_SHOWMAXIMIZED); // write ifs for checking errors!!
        }
    }
    this->fullysetup = true;

    return 0;
}

int mainwin::initControl(){
    
    return 1;
}

void mainwin::saveWndSize(){
    RECT rtWinCoor;
    if (GetWindowRect(this->hWnd, &rtWinCoor)){
        settings::winPosX = rtWinCoor.left; // pos & widthheight should be changed together to cope with usedefault.
        settings::winPosY = rtWinCoor.top;
        settings::winWidth = rtWinCoor.right - rtWinCoor.left;
        settings::winHeight = rtWinCoor.bottom - rtWinCoor.top;
        settings::winPosUseDefault = false;
    } else {
        statechk::errMsgBox(L"1-2", false, true);
    }
}

void mainwin::wndResize(WPARAM wParam, LPARAM lParam){
    if (this->fullysetup){
        if (wParam == SIZE_MAXIMIZED){
            settings::winMaxim = 1;
        } else if (!wParam){ // restored
            settings::winMaxim = 0;
            this->saveWndSize();
        }
    } else if (!wParam) {
            this->saveWndSize();
    }
}

void mainwin::wndMove(WPARAM wParam, LPARAM lParam){ // also called when resize occurs, including minimizing
    WINDOWPLACEMENT wp = {};
    wp.length = sizeof(WINDOWPLACEMENT);
    if (statechk::errMsgChk(GetWindowPlacement(this->hWnd, &wp), L"1-3", false)){
        if (wp.showCmd == SW_SHOWNORMAL){ // not when minimized
            this->saveWndSize();
        }
    }
}

LRESULT CALLBACK MainWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg) // 반드시 return 0;을 쓰도록 한다!!
    {
        case WM_DESTROY:
        {
            startup::wndClosed(hWnd);
            return 0;
        }
        case WM_SIZE:
        {
            startup::getMainWin(hWnd)->wndResize(wParam, lParam);
            return DefWindowProc(hWnd, uMsg, wParam, lParam);
        }
        case WM_WINDOWPOSCHANGED:
        {
            startup::getMainWin(hWnd)->wndMove(wParam, lParam);
            return DefWindowProc(hWnd, uMsg, wParam, lParam);
        }
        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            // All painting occurs here, between BeginPaint and EndPaint.

            FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_BACKGROUND + 1));

            EndPaint(hWnd, &ps);

            return 0;
        }

        default:
        {
            return DefWindowProc(hWnd, uMsg, wParam, lParam);
        }
    }
}