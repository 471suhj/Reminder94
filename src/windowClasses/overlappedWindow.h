#ifndef WINDOW_CLASSES__WINDOW_H
#define WINDOW_CLASSES__WINDOW_H

#include <unordered_map>
#include <string_view>
#include <windows.h>
#include "winTasks/screen.h"

class WndOverlapped {

public:

    WndOverlapped(const wchar_t* wndClass_);
    WndOverlapped() = delete;
    WndOverlapped(WndOverlapped&) = delete;
    WndOverlapped& operator=(WndOverlapped&) = delete;

    inline int pxC(int val) {
        return screen::applyDpiConversion(this->hWnd, val, true);
    }

    inline int pxU(int val) {
        return screen::applyDpiConversion(this->hWnd, val, false);
    }

    inline int rPxC(int val) {
        return screen::reverseApplyDpiConversion(this->hWnd, val, true);
    }

    inline int rPxU(int val) {
        return screen::reverseApplyDpiConversion(this->hWnd, val, false);
    }

    bool forceDelete();

protected:

    static bool trySetProperty(HINSTANCE hInstance_);
    static HINSTANCE getHInstance();
    static LRESULT wndProcSorter(const wchar_t* wndClass_, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

    virtual ~WndOverlapped() = default;

    void initialize(HWND hWnd);

    HWND getHWnd();

    virtual void closeWindow();

    virtual LRESULT wndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    
    virtual bool isEligibleForAutoDeletion();

private:

    static bool isPropertySet;
    static HINSTANCE hInstance;
    static std::unordered_map<std::wstring_view, std::unordered_map<HWND, WndOverlapped*>> openWindows;

    const wchar_t* wndClass;
    bool isInitialized = false;

    HWND hWnd = nullptr;

};

#endif