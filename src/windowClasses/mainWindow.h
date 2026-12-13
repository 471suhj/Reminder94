#ifndef WINDOW_CLASSES__MAIN_WINDOW_H
#define WINDOW_CLASSES__MAIN_WINDOW_H

#include <windows.h>
#include <unordered_map>

#include "windowClasses/window.h"

class WndMainWindow: public WndWindow {

public:

    static bool trySetProperty(HINSTANCE hInstance_);

    WndMainWindow();
    WndMainWindow(WndMainWindow&) = delete;
    WndMainWindow& operator=(WndMainWindow&) = delete;

    HWND initialize();

protected:

    virtual ~WndMainWindow() override;

    virtual LRESULT wndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) override;

private:

    static bool isPropertySet;

    static bool isClassRegistered;
    static constexpr const wchar_t* wndClass_ = L"MainWndClass";

    static std::unordered_map<HWND, WndMainWindow*> openWindows;

    static bool tryRegisterClass();
    static LRESULT CALLBACK wndProcSorter(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

    bool isInitialized = false;

};

#endif