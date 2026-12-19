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

LRESULT WndWindow::wndProcSorter(const wchar_t* wndClass_, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    wstring_view wndClassView(wndClass_);
    unordered_map<HWND, WndWindow*>& mapForWndClass = openWindows[wndClassView];

    if (uMsg == WM_NCCREATE) {
        WndWindow* newWindow = static_cast<WndWindow*>(reinterpret_cast<CREATESTRUCT*>(lParam)->lpCreateParams);
        mapForWndClass.insert({hWnd, newWindow});
        newWindow->hWnd = hWnd;
    }

    auto window = mapForWndClass.find(hWnd);
    if (window == mapForWndClass.end()) {
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);
    }
    
    return window->second->wndProc(hWnd, uMsg, wParam, lParam);
}

HWND WndWindow::getHWnd() {
    return this->hWnd;
}

WndWindow::WndWindow(const wchar_t* wndClass_): wndClass(wndClass_) {

}

bool WndWindow::forceDelete() {
    if (WndWindow::isEligibleForAutoDeletion()) {
        return false;
    }

    delete this;

    return true;
}

void WndWindow::initialize([[maybe_unused]] HWND hWnd_) {
    if (this->isInitialized) {
        return;
    }

    this->isInitialized = true;
}

LRESULT WndWindow::wndProc(HWND hWnd_, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_NCDESTROY:
        {
            openWindows[wndClass].erase(hWnd_);

            if (this->isEligibleForAutoDeletion()) {
                delete this;
            }
            return 0;
        }
    }

    return DefWindowProcW(hWnd_, uMsg, wParam, lParam);
}

void WndWindow::closeWindow() {
    if (this->isInitialized) {
        notif::showErrorMessageWhenApplicable(DestroyWindow(hWnd), L"7-1", false);
    }
}

bool WndWindow::isEligibleForAutoDeletion() {
    return this->isInitialized;
}