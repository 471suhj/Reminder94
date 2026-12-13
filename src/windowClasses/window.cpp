#include "windowClasses/window.h"

#include <windows.h>

#include "settings.h"
#include "winTasks/notif.h"

// error: CODE 7, available from 2

bool WndWindow::isPropertySet = false;
HINSTANCE WndWindow::hInstance = nullptr;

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
    return DefWindowProc(hWnd_, uMsg, wParam, lParam);
}

void WndWindow::closeWindow() {
    if (isInitialized) {
        notif::showErrorMessageWhenApplicable(DestroyWindow(hWnd), L"7-1", false);
    }

    delete this;
}