#include "windowClasses/mainWindow.h"

#include <windows.h>

#include "winTasks/notif.h"
#include "specs.h"
#include "resources.h"
#include "settings.h"

// error: CODE 8, available from 5

using namespace std;

bool WndMainWindow::isPropertySet = false;

bool WndMainWindow::isClassRegistered = false;

// false when already set
bool WndMainWindow::trySetProperty(HINSTANCE hInstance_) {
    if (isPropertySet) {
        return false;
    }

    WndWindow::trySetProperty(hInstance_);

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

    HINSTANCE hInstance = WndWindow::getHInstance();

    WNDCLASSEX wndClass = {};

    wndClass.cbSize = sizeof(WNDCLASSEX); // set this before calling GetClassInfoEx
    wndClass.lpfnWndProc = wndProcWrapper;
    wndClass.hInstance = hInstance;
    wndClass.style = CS_DBLCLKS;
    wndClass.lpszClassName = wndClassStatic;
    wndClass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wndClass.hIconSm = static_cast<HICON>(LoadImage(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN_SML), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_SHARED));
    wndClass.hCursor = LoadCursor(NULL, IDC_ARROW); // needs to be null to load standard!

    if (!RegisterClassEx(&wndClass)){
        notif::showErrorMessage(L"8-1", true);
        return false;
    }

    isClassRegistered = true;

    return true;
}

LRESULT CALLBACK WndMainWindow::wndProcWrapper(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    return WndWindow::wndProcSorter(wndClassStatic, hWnd, uMsg, wParam, lParam);
}

WndMainWindow::WndMainWindow(): WndWindow(wndClassStatic) {
    
}

WndMainWindow::~WndMainWindow() {

}

HWND WndMainWindow::initialize(int nCmdShow) {
    if (!isClassRegistered) {
        if (!tryRegisterClass()) {
            return 0;
        }
    }

    if (isInitialized) {
        return WndWindow::getHWnd();
    }

    HINSTANCE instanceHandle = WndWindow::getHInstance();

    DWORD windowStyle = WS_OVERLAPPEDWINDOW;
    if ((!settings::winPosUseDefault) && settings::winMaxim){
        windowStyle |= WS_MAXIMIZE;
    }

    HMENU menu = LoadMenu(instanceHandle, MAKEINTRESOURCE(IDN_MNUMAIN));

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
        static_cast<WndWindow*>(this)       // Additional application data
    );

    if (windowHandle) {
        WndWindow::initialize(windowHandle);
        this->setupWindow(nCmdShow);

        isInitialized = true;
    } else {
        DestroyMenu(menu);
    }

    return windowHandle;
}

void WndMainWindow::setupWindow([[maybe_unused]] int nCmdShow) {

}

// wParam: The type of resizing requested
// lParam: new width/height of the client area
LRESULT WndMainWindow::windowResized(WPARAM wParam, LPARAM lParam){
    if (this->isInitialized) {
        if (wParam == SIZE_MAXIMIZED){
            settings::mainWindow::updateWindowState(true);
        } else if (!wParam){ // restored
            settings::mainWindow::updateWindowState(false);
            settings::mainWindow::updateSize(LOWORD(lParam), HIWORD(lParam));
        }
    }

    return 0; // should return zero.
}

LRESULT WndMainWindow::windowMoved(WPARAM, LPARAM lParam) {
    WINDOWPLACEMENT wp = {};
    wp.length = sizeof(WINDOWPLACEMENT);
    if (notif::showErrorMessageWhenApplicable(GetWindowPlacement(this->getHWnd(), &wp), L"8-4", false)){
        if (wp.showCmd == SW_SHOWNORMAL){
            settings::mainWindow::updateLocation(LOWORD(lParam), HIWORD(lParam));
        }
    }

    return 0; // should return zero.
}

LRESULT WndMainWindow::wndProc(HWND hWnd_, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch(uMsg) {
        case WM_SIZE:
            return windowResized(wParam, lParam);
        case WM_MOVE:
            return windowMoved(wParam, lParam);
    }

    return WndWindow::wndProc(hWnd_, uMsg, wParam, lParam);
}
