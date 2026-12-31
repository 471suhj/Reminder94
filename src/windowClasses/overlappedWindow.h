#ifndef WINDOW_CLASSES__OVERLAPPED_WINDOW_H
#define WINDOW_CLASSES__OVERLAPPED_WINDOW_H

#include <unordered_map>
#include <string_view>
#include <windows.h>
#include "winTasks/screen.h"

class WndOverlapped {

protected:

    static bool trySetProperty(HINSTANCE hInstance_);
    static HINSTANCE getHInstance();
    static LRESULT wndProcSorter(const wchar_t* wndClass_, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    static BOOL CALLBACK setFont(HWND hWnd_, LPARAM lParam);
    static BOOL CALLBACK updateFont(HWND hWnd_, LPARAM lParam);

private:

    static bool isPropertySet;
    static HINSTANCE hInstance;
    static std::unordered_map<std::wstring_view, std::unordered_map<HWND, WndOverlapped*>> openWindows;

public:

    WndOverlapped(const wchar_t* wndClass_, void (*onObjectDeletion_)(WndOverlapped* inst));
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

    virtual HWND initialize(int nCmdShow);

    bool forceDelete();
    
    HFONT getFont(bool update);
    HWND getHWnd();
    bool setWindowText(std::wstring_view title);
    void forceCloseWindow();

protected:

    virtual ~WndOverlapped();

    virtual bool tryRegisterClassInst() = 0;
    virtual HWND createWindow() = 0;
    virtual void setWindowLocation() = 0;
    virtual void setupControls();
    virtual void showWindow(int nCmdShow);
    virtual void setAllFonts(HFONT font, bool update);
    virtual void closeWindow();

    virtual LRESULT onDpiChanged(WPARAM wParam, LPARAM lParam);
    virtual LRESULT wndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    virtual bool isEligibleForAutoDeletion();

    void deleteOldFont();

private:

    const wchar_t* wndClass;
    bool isInitialized = false;
    bool isUnderDeletion = false;
    void (*onObjectDeletion)(WndOverlapped* inst);

    HWND hWnd = nullptr;
    HFONT hFont = nullptr;
    HFONT hFontOld = nullptr;

    void deleteInstance();
};

#endif