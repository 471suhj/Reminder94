#include "windowClasses/mainWindow.h"

#include <windows.h>

#include "winTasks/notif.h"
#include "specs.h"
#include "resources.h"
#include "settings.h"

// error: CODE 8, available from 3

using namespace std;

bool WndMainWindow::isPropertySet = false;

bool WndMainWindow::isClassRegistered = false;

unordered_map<HWND, WndMainWindow*> WndMainWindow::openWindows;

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
    wndClass.lpfnWndProc = wndProcSorter;
    wndClass.hInstance = hInstance;
    wndClass.style = CS_DBLCLKS;
    wndClass.lpszClassName = wndClass_;
    wndClass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wndClass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN_SML));
    wndClass.hCursor = LoadCursor(NULL, IDC_ARROW); // needs to be null to load standard!

    if (!RegisterClassEx(&wndClass)){
        notif::showErrorMessage(L"8-1", true);
        return false;
    }

    isClassRegistered = true;

    return true;
}

LRESULT CALLBACK WndMainWindow::wndProcSorter(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_NCCREATE) {
        openWindows.insert({hWnd, reinterpret_cast<WndMainWindow*>(lParam)});

        return TRUE;
    }

    auto val = openWindows.find(hWnd);

    if (val == openWindows.end()) {
        static bool failedBefore = false;
        if (!failedBefore) {
            notif::showErrorMessage(L"8-2", false);
            failedBefore = true;
        }
        return DefWindowProc(hWnd, uMsg, wParam, lParam);
    }

    return val->second->wndProc(hWnd, uMsg, wParam, lParam);
}

WndMainWindow::WndMainWindow(): WndWindow(wndClass_) {
    
}

WndMainWindow::~WndMainWindow() {

}

HWND WndMainWindow::initialize() {
    if (!isClassRegistered) {
        if (!tryRegisterClass()) {
            return 0;
        }
    }

    if (isInitialized) {
        return WndWindow::getHWnd();
    }

    HINSTANCE hInstance_ = WndWindow::getHInstance();

    DWORD dwMaxim = 0;
        if ((!settings::winPosUseDefault) && settings::winMaxim){
            dwMaxim = WS_MAXIMIZE;
        }

    HMENU menu = LoadMenu(hInstance_, MAKEINTRESOURCE(IDN_MNUMAIN));

    HWND handle = CreateWindowExW(
        0,                                 // Optional window styles.
        wndClass_,            // Window class
        APP_NAME, // Window text
        WS_OVERLAPPEDWINDOW | dwMaxim,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL,      // Parent window
        menu,      // Menu
        hInstance_, // Instance handle
        this       // Additional application data
    );

    if (handle) {
        WndWindow::initialize(handle);
        isInitialized = true;
    } else {
        DestroyMenu(menu);
    }

    return handle;
}

LRESULT WndMainWindow::wndProc(HWND hWnd_, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_NCDESTROY:
        {
            openWindows.erase(hWnd_);

            return 0;
        }
    }

    return WndWindow::wndProc(hWnd_, uMsg, wParam, lParam);
}
