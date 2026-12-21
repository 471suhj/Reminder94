#ifndef WINDOW_CLASSES__MAIN_WINDOW_H
#define WINDOW_CLASSES__MAIN_WINDOW_H

#include <windows.h>

#include "windowClasses/overlappedWindow.h"

class WndMainWindow: public WndOverlapped {

public:

    static bool trySetProperty(HINSTANCE hInstance_);

private:

    static bool isPropertySet;

    static bool isClassRegistered;

    static constexpr wchar_t wndClassStatic[] = L"MainWndClass";

    static bool tryRegisterClass();
    static LRESULT CALLBACK wndProcWrapper(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

public:

    WndMainWindow();
    WndMainWindow(WndMainWindow&) = delete;
    WndMainWindow& operator=(WndMainWindow&) = delete;

    HWND initialize(int nCmdShow) override;

protected:

    virtual ~WndMainWindow() override;

    virtual bool isEligibleForAutoDeletion() override;

private:

    bool isInitialized = false;

    virtual bool tryRegisterClassInst() override;
    virtual HWND createWindow() override;
    virtual void setWindowLocation() override;
    virtual void showWindow(int nCmdShow) override;

    void onWindowPosChanged(WPARAM, LPARAM lParam);

    virtual LRESULT wndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) override;

};

#endif