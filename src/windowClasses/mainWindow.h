#ifndef WINDOW_CLASSES__MAIN_WINDOW_H
#define WINDOW_CLASSES__MAIN_WINDOW_H

#include <windows.h>

#include "windowClasses/overlappedWindow.h"

class WndMainWindow: public WndOverlapped {

public:

    static bool trySetProperty(HINSTANCE hInstance_);

    WndMainWindow();
    WndMainWindow(WndMainWindow&) = delete;
    WndMainWindow& operator=(WndMainWindow&) = delete;

    HWND initialize(int nCmdShow);

protected:

    virtual ~WndMainWindow() override;

    virtual bool isEligibleForAutoDeletion() override;

private:

    static bool isPropertySet;

    static bool isClassRegistered;

    static constexpr const wchar_t* wndClassStatic = L"MainWndClass";

    static bool tryRegisterClass();
    static LRESULT CALLBACK wndProcWrapper(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    static BOOL CALLBACK setFont(HWND hWnd_, LPARAM lParam);

    bool isInitialized = false;

    void setupWindow(int nCmdShow);
    void setWindowLocation();
    void setupControls();
    void showWindow(int nCmdShow);

    void windowPosChanged(WPARAM, LPARAM lParam);

    virtual LRESULT wndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) override;

};

#endif