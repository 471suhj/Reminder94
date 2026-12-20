#include "windowClasses/mainWindow.h"

#include <algorithm>
#include <windows.h>

#include "winTasks/notif.h"
#include "specs.h"
#include "resources.h"
#include "settings.h"

// error: CODE 8, available from 7

using namespace std;

bool WndMainWindow::isPropertySet = false;

bool WndMainWindow::isClassRegistered = false;

// false when already set
bool WndMainWindow::trySetProperty(HINSTANCE hInstance_) {
    if (isPropertySet) {
        return false;
    }

    WndOverlapped::trySetProperty(hInstance_);

    isPropertySet = true;

    return true;
}

bool WndMainWindow::tryRegisterClass() {
    if (isClassRegistered) {
        return true;
    }

    if (!isPropertySet) {
        return false;
    }

    HINSTANCE hInstance = WndOverlapped::getHInstance();

    WNDCLASSEX wndClass = {};

    wndClass.cbSize = sizeof(WNDCLASSEX); // set this before calling GetClassInfoEx
    wndClass.lpfnWndProc = wndProcWrapper;
    wndClass.hInstance = hInstance;
    wndClass.style = CS_DBLCLKS;
    wndClass.lpszClassName = wndClassStatic;
    wndClass.hIcon = LoadIconW(hInstance, MAKEINTRESOURCE(RES_ICON_MAIN));
    wndClass.hIconSm = static_cast<HICON>(LoadImageW(hInstance, MAKEINTRESOURCE(RES_ICON_MAIN_SML), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_SHARED));
    wndClass.hCursor = LoadCursorW(NULL, IDC_ARROW); // needs to be null to load standard!

    if (!RegisterClassEx(&wndClass)){
        notif::showErrorMessage(L"8-1", true);
        return false;
    }

    isClassRegistered = true;

    return true;
}

LRESULT CALLBACK WndMainWindow::wndProcWrapper(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    return WndOverlapped::wndProcSorter(wndClassStatic, hWnd, uMsg, wParam, lParam);
}

BOOL CALLBACK WndMainWindow::setFont(HWND hWnd_, LPARAM lParam){
    SendMessage(hWnd_, WM_SETFONT, (WPARAM) lParam, 0);
    return TRUE; // to continue enumerating
}

WndMainWindow::WndMainWindow(): WndOverlapped(wndClassStatic) {
    
}

WndMainWindow::~WndMainWindow() {

}

bool WndMainWindow::isEligibleForAutoDeletion() {
    return this->isInitialized && WndOverlapped::isEligibleForAutoDeletion();
}

HWND WndMainWindow::initialize(int nCmdShow) {
    if (!isClassRegistered) {
        if (!tryRegisterClass()) {
            return 0;
        }
    }

    if (this->isInitialized) {
        return WndOverlapped::getHWnd();
    }

    HINSTANCE instanceHandle = WndOverlapped::getHInstance();

    DWORD windowStyle = WS_OVERLAPPEDWINDOW;
    if ((!settings::winPosUseDefault) && settings::winMaxim){
        windowStyle |= WS_MAXIMIZE;
    }

    HMENU menu = LoadMenuW(instanceHandle, MAKEINTRESOURCE(RES_MENUEX_MAINWND_MAIN));

    HWND windowHandle = CreateWindowExW(
        0,                                 // Optional window styles.
        wndClassStatic,            // Window class
        APP_NAME, // Window text
        windowStyle,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL,      // Parent window
        menu,      // Menu
        instanceHandle, // Instance handle
        static_cast<WndOverlapped*>(this)       // Additional application data
    );

    if (windowHandle) {
        WndOverlapped::initialize(windowHandle);
        this->setupWindow(nCmdShow);

        this->isInitialized = true;
    } else {
        DestroyMenu(menu);
    }

    return windowHandle;
}

void WndMainWindow::setupWindow(int nCmdShow) {
    setWindowLocation();
    setupControls();
    showWindow(nCmdShow);
}

void WndMainWindow::setWindowLocation() {
    if (settings::mainWindow::getUseDefaultPosition()) {
        return;
    }

    int width = 0, height = 0, x = 0, y = 0;
    settings::mainWindow::applyCascadeWhenNeeded();
    settings::mainWindow::getSizeAndLocation(&x, &y, &width, &height);

    x = pxU(x);
    y = pxC(y);
    width = max(pxC(width), GetSystemMetrics(SM_CXMINTRACK));
    height = max(pxC(height), GetSystemMetrics(SM_CYMINTRACK));

    MoveWindow(this->getHWnd(), x, y, width, height, FALSE); // needed to determine the monitor intersecting the most with the window in MonitorFromWindow

    // adjust when the window goes out of screen
    HMONITOR monitor = MonitorFromWindow(this->getHWnd(), MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (notif::showErrorMessageWhenApplicable(GetMonitorInfoW(monitor, &mi), L"8-5", false)){
        if (mi.rcWork.right < x + width){
            x = mi.rcWork.left;
        }
        if (mi.rcWork.bottom < y + height){
            y = mi.rcWork.top;
        }
        MoveWindow(this->getHWnd(), x, y, width, height, FALSE);
    }

}

void WndMainWindow::setupControls() {
    // setup controls here

    NONCLIENTMETRICSW ncm{};
    ncm.cbSize = sizeof(ncm);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, 0, &ncm, 0);
    HFONT font = CreateFontIndirectW(&(ncm.lfMenuFont));
    notif::showErrorMessageWhenApplicable(font, L"8-6", false, true);

    EnumChildWindows(this->getHWnd(), static_cast<WNDENUMPROC>(WndMainWindow::setFont), reinterpret_cast<LPARAM>(font));
}

void WndMainWindow::showWindow(int nCmdShow) {
    if (nCmdShow == SW_SHOWDEFAULT && !settings::mainWindow::getUseDefaultPosition() && settings::mainWindow::getIfMaximized()) {
        nCmdShow = SW_SHOWMAXIMIZED;
    }

    ShowWindow(this->getHWnd(), nCmdShow);
}

// NOTE on window positioning events
// DefWindowProcW should be called to get WM_SIZE and WM_MOVE
// windowPosChanged is needed: WM_SIZE and WM_MOVE will provide the values for client area.
// using WM_SIZE and WM_MOVE instead: GetWindowRect returns both size and position, and calling it both on WM_SIZE and WM_MOVE is unnecessary
// WM_SIZE is needed to determine the window state (maximized, ...), but it can also be done with GetWindowPlacement and then using the  showCmd field
void WndMainWindow::windowPosChanged(WPARAM, LPARAM lParam){
    if (!(this->isInitialized)) {
        return;
    }

    WINDOWPOS* pos = reinterpret_cast<WINDOWPOS*>(lParam);

    WINDOWPLACEMENT wp = {};
    wp.length = sizeof(WINDOWPLACEMENT);
    if (notif::showErrorMessageWhenApplicable(GetWindowPlacement(this->getHWnd(), &wp), L"8-4", false)){
        if (wp.showCmd == SW_NORMAL){
            settings::mainWindow::updateLocation(rPxU(pos->x), rPxU(pos->y));
            settings::mainWindow::updateSize(rPxC(pos->cx), rPxC(pos->cy));
            settings::mainWindow::updateWindowState(false);
        } else if (wp.showCmd == SW_MAXIMIZE) {
            settings::mainWindow::updateWindowState(true);
        }
    }
}

LRESULT WndMainWindow::wndProc(HWND hWnd_, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch(uMsg) {
        case WM_WINDOWPOSCHANGED: // WM_SIZE, WM_MOVE not sent when WM_WINDOWPOSCHANGED is not handled by DefWindowProcW (the function sends WM_SIZE and WM_MOVE)
            windowPosChanged(wParam, lParam);
            return 0; // should always return zero.
    }

    return WndOverlapped::wndProc(hWnd_, uMsg, wParam, lParam);
}
