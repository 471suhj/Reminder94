#include "windowClasses/overlappedWindow.h"

#include <string_view>
#include <windows.h>

#include "settings.h"
#include "winTasks/notif.h"
#include "winTasks/helper.h"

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

BOOL CALLBACK WndOverlapped::setFont(HWND hWnd_, LPARAM lParam){
    SendMessageW(hWnd_, WM_SETFONT, static_cast<WPARAM>(lParam), FALSE);
    return TRUE; // to continue enumerating
}

BOOL CALLBACK WndOverlapped::updateFont(HWND hWnd_, LPARAM lParam){
    SendMessageW(hWnd_, WM_SETFONT, static_cast<WPARAM>(lParam), TRUE);
    return TRUE; // to continue enumerating
}

HWND WndOverlapped::getHWnd() {
    return this->hWnd;
}

bool WndOverlapped::setWindowText(wstring_view title) {
    if (!this->hWnd) {
        return false;
    }

    return static_cast<bool>(SetWindowTextW(this->hWnd, title.data()));
}

WndOverlapped::WndOverlapped(const wchar_t* wndClass_, void (*onObjectDeletion_)(WndOverlapped* inst)): wndClass{wndClass_}, onObjectDeletion{onObjectDeletion_} {

}

WndOverlapped::~WndOverlapped() {
    if (hFont) {
        DeleteObject(hFont);
    }

    if (hFontOld) {
        DeleteObject(hFontOld);
    }
}

bool WndOverlapped::forceDelete() {
    if (WndOverlapped::isEligibleForAutoDeletion()) {
        return false;
    }

    this->deleteInstance();

    return true;
}

HFONT WndOverlapped::getFont(bool update) {
    if (hFont && update) {
        if (hFontOld) {
            DeleteObject(hFontOld);
        }
        hFontOld = hFont;
        hFont = nullptr;
    }

    if (!hFont) {
        NONCLIENTMETRICSW ncm{};
        ncm.cbSize = sizeof(ncm);
        helper::systemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, 0, &ncm, 0, helper::getDpiForWindow(hWnd));
        hFont = CreateFontIndirectW(&(ncm.lfMessageFont));
        notif::showErrorMessageWhenApplicable(hFont, L"8-6", false, true);
    }

    return hFont;
}

void WndOverlapped::deleteOldFont() {
    if (hFontOld) {
        DeleteObject(hFontOld);
        hFontOld = nullptr;
    }
}

HWND WndOverlapped::initialize(int nCmdShow) {
    if (!this->isPropertySet) {
        return nullptr;
    }

    if (!this->tryRegisterClassInst()) {
        return nullptr;
    }

    if (this->isInitialized) {
        return this->getHWnd();
    }

    HWND windowHandle = this->createWindow();

    if (windowHandle) {
        this->setWindowLocation();
        this->setupControls();
        this->showWindow(nCmdShow);

        this->isInitialized = true;
    }

    return windowHandle;
}

void WndOverlapped::setupControls() {
    // setup controls here

    this->setAllFonts(this->getFont(false), false);
}

void WndOverlapped::showWindow(int nCmdShow) {
    ShowWindow(this->hWnd, nCmdShow);
}

void WndOverlapped::forceCloseWindow() {
    this->closeWindow();
}

void WndOverlapped::setAllFonts(HFONT font, bool update) {
    if (font) {
        EnumChildWindows(this->getHWnd(), static_cast<WNDENUMPROC>(update ? WndOverlapped::updateFont : WndOverlapped::setFont), reinterpret_cast<LPARAM>(font));
    }
}

LRESULT WndOverlapped::onDpiChanged([[maybe_unused]] WPARAM wParam, LPARAM lParam) {
    const RECT* newLoc = reinterpret_cast<const RECT*>(lParam);

    MoveWindow(hWnd, newLoc->left, newLoc->top, newLoc->right - newLoc->left, newLoc->bottom - newLoc->top, TRUE);

    this->setAllFonts(getFont(true), true);
    deleteOldFont();

    return 0; // should always return zero.
}

LRESULT WndOverlapped::wndProc(HWND hWnd_, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_NCDESTROY:
        {
            openWindows[wndClass].erase(hWnd_);

            if (this->isEligibleForAutoDeletion()) {
                this->deleteInstance();
            }
            return 0;
        }

        case WM_DPICHANGED:
            return onDpiChanged(wParam, lParam);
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

void WndOverlapped::deleteInstance() {
    if (this->isUnderDeletion) { // onObjectDeletion may call deleteInstance again
        return;
    }

    this->isUnderDeletion = true;

    if (onObjectDeletion) {
        onObjectDeletion(this);
    }

    delete this;
}