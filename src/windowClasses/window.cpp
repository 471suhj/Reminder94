#include "windowClasses/window.h"

#include <string_view>
#include <windows.h>

#include "settings.h"
#include "winTasks/notif.h"

// error: CODE 7, available from 3

using namespace std;

bool WndWindow::isPropertySet = false;
HINSTANCE WndWindow::hInstance = nullptr;
unordered_map<wstring_view, unordered_map<HWND, WndWindow*>> WndWindow::openWindows;

// false when already set
bool WndWindow::trySetProperty(HINSTANCE hInstance_) {
    if (isPropertySet) {
        return false;
    }

    hInstance = hInstance_;

    isPropertySet = true;

    return true;
}

HINSTANCE WndWindow::getHInstance() {
    return hInstance;
}

HWND WndWindow::getHWnd() {
    return this->hWnd;
}

LRESULT WndWindow::wndProcSorter(const wchar_t* wndClass_, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    wstring_view wndClassView(wndClass_);
    unordered_map<HWND, WndWindow*>& mapForWndClass = openWindows[wndClassView];

    if (uMsg == WM_NCCREATE) {
        mapForWndClass.insert({hWnd, reinterpret_cast<WndWindow*>(lParam)});
    }

    auto window = mapForWndClass.find(hWnd);
    if (window == mapForWndClass.end()) {
        static bool failedBefore = false;
        if (!failedBefore) {
            notif::showErrorMessage(L"7-2", false);
            failedBefore = true;
        }
        return DefWindowProc(hWnd, uMsg, wParam, lParam);
    }
    
    return window->second->wndProc(hWnd, uMsg, wParam, lParam);
}

WndWindow::WndWindow(const wchar_t* wndClass_): wndClass(wndClass_) {

}

void WndWindow::initialize(HWND hWnd_) {
    if (isInitialized) {
        return;
    }

    this->hWnd = hWnd_;

    isInitialized = true;
}

LRESULT WndWindow::wndProc(HWND hWnd_, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_NCDESTROY:
        {
            openWindows[wndClass].erase(hWnd_);

            return 0;
        }
    }

    return DefWindowProc(hWnd_, uMsg, wParam, lParam);
}

void WndWindow::closeWindow() {
    if (isInitialized) {
        notif::showErrorMessageWhenApplicable(DestroyWindow(hWnd), L"7-1", false);
    }

    delete this;
}