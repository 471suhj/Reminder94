#include "windowClasses/overlappedWindow.h"

#include <string_view>
#include <windows.h>

#include "settings.h"
#include "winTasks/notif.h"

// error: CODE 7, available from 3

using namespace std;

bool WndOverlapped::isPropertySet = false;
HINSTANCE WndOverlapped::hInstance = nullptr;
unordered_map<wstring_view, unordered_map<HWND, WndOverlapped*>> WndOverlapped::openWindows;

// false when already set
bool WndOverlapped::trySetProperty(HINSTANCE hInstance_) {
    if (isPropertySet) {
        return false;
    }

    hInstance = hInstance_;

    isPropertySet = true;

    return true;
}

HINSTANCE WndOverlapped::getHInstance() {
    return hInstance;
}

LRESULT WndOverlapped::wndProcSorter(const wchar_t* wndClass_, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    wstring_view wndClassView(wndClass_);
    unordered_map<HWND, WndOverlapped*>& mapForWndClass = openWindows[wndClassView];

    if (uMsg == WM_NCCREATE) {
        WndOverlapped* newWindow = static_cast<WndOverlapped*>(reinterpret_cast<CREATESTRUCT*>(lParam)->lpCreateParams);
        mapForWndClass.insert({hWnd, newWindow});
        newWindow->hWnd = hWnd;
    }

    auto window = mapForWndClass.find(hWnd);
    if (window == mapForWndClass.end()) {
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);
    }
    
    return window->second->wndProc(hWnd, uMsg, wParam, lParam);
}

HWND WndOverlapped::getHWnd() {
    return this->hWnd;
}

WndOverlapped::WndOverlapped(const wchar_t* wndClass_): wndClass(wndClass_) {

}

bool WndOverlapped::forceDelete() {
    if (WndOverlapped::isEligibleForAutoDeletion()) {
        return false;
    }

    delete this;

    return true;
}

void WndOverlapped::initialize([[maybe_unused]] HWND hWnd_) {
    if (this->isInitialized) {
        return;
    }

    this->isInitialized = true;
}

LRESULT WndOverlapped::wndProc(HWND hWnd_, UINT uMsg, WPARAM wParam, LPARAM lParam) {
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

void WndOverlapped::closeWindow() {
    if (this->isInitialized) {
        notif::showErrorMessageWhenApplicable(DestroyWindow(hWnd), L"7-1", false);
    }
}

bool WndOverlapped::isEligibleForAutoDeletion() {
    return this->isInitialized;
}