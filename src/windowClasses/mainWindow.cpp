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

HWND WndMainWindow::initialize() {
    if (!isClassRegistered) {
        if (!tryRegisterClass()) {
            return 0;
        }
    }

    if (isInitialized) {
        return WndWindow::getHWnd();
    }

    HINSTANCE instanceHandle = WndWindow::getHInstance();

    DWORD dwMaxim = 0;
        if ((!settings::winPosUseDefault) && settings::winMaxim){
            dwMaxim = WS_MAXIMIZE;
        }

    HMENU menu = LoadMenu(instanceHandle, MAKEINTRESOURCE(IDN_MNUMAIN));

    HWND windowHandle = CreateWindowExW(
        0,                                 // Optional window styles.
        wndClassStatic,            // Window class
        APP_NAME, // Window text
        WS_OVERLAPPEDWINDOW | dwMaxim,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL,      // Parent window
        menu,      // Menu
        instanceHandle, // Instance handle
        this       // Additional application data
    );

    if (windowHandle) {
        WndWindow::initialize(windowHandle);
        isInitialized = true;
    } else {
        DestroyMenu(menu);
    }

    return windowHandle;
}

LRESULT WndMainWindow::wndProc(HWND hWnd_, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    return WndWindow::wndProc(hWnd_, uMsg, wParam, lParam);
}
