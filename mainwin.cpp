#include <windows.h>
#include <commctrl.h>
#include <string>
#include <stdexcept>
#include <algorithm>
#include "commparts.h"

// error codes: CODE1; available from 3

static void wndMainStartup(HWND);
static void wndMainResize(HWND);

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
    RECT rtWinCoor;
    if (GetWindowRect(this->hWnd, &rtWinCoor)){
        settings::winPosX = rtWinCoor.left;
        settings::winPosY = rtWinCoor.top;
        settings::winWidth = rtWinCoor.right - rtWinCoor.left;
        settings::winHeight = rtWinCoor.bottom - rtWinCoor.top;
        settings::winPosUseDefault = false;
    } else {
        statechk::errMsgBox(L"1-2", false, true);
    }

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

    hWnd_main = CreateWindowEx(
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

int mainwin::setupWnd(int nCmdShow){ // including showing the window
    if (!settings::winPosUseDefault){
        int xmin = GetSystemMetrics(SM_XVIRTUALSCREEN);
        int ymin = GetSystemMetrics(SM_YVIRTUALSCREEN);
        int posX = std::max(xmin - settings::winWidth + 10, settings::winPosX);
        posX = std::min(posX, xmin + GetSystemMetrics(SM_CXVIRTUALSCREEN) + settings::winWidth - 10);
        int posY = std::max(ymin - settings::winHeight + 10, settings::winPosY);
        posY = std::min(posY, ymin + GetSystemMetrics(SM_CYVIRTUALSCREEN) + settings::winHeight - 10);
        MoveWindow(this->hWnd, posX, posY, settings::winWidth, settings::winHeight, FALSE);
    }

    if (!this->wsPath.empty()){
        std::wstring wsTitle = this->wsPath;
        wsTitle.append(L" - ");
        wsTitle.append(statechk::wcAppName);
        SetWindowTextW(this->hWnd, wsTitle.c_str());
    }

    ShowWindow(this->hWnd, nCmdShow); // write ifs for checking errors!!
    return 0;
}

int mainwin::initControl(){
    
    return 1;
}

LRESULT CALLBACK MainWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg) // 반드시 return 0;을 쓰도록 한다!!
    {
        case WM_CREATE:
        {
            wndMainStartup(hWnd);
            return 0;
        }
        case WM_DESTROY:
        {
            startup::wndClosed(hWnd);
            return 0;
        }
        case WM_SIZE:
        {
            wndMainResize(hWnd);
            return 0;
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

static void wndMainStartup(HWND hWnd){

}

static void wndMainResize(HWND hWnd){

}