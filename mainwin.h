#ifndef MAINWIN_H
#define MAINWIN_H
#include <windows.h>

namespace startup{
    void registMainWndCls(HINSTANCE hInstance);
}

class mainwin {
public:
    mainwin(HINSTANCE hInstance);
    mainwin(HINSTANCE hInstance, std::wstring wsPath);
    mainwin(const mainwin& mw);
    const mainwin& operator=(const mainwin& mw);
    ~mainwin();
    
    HWND createWnd(const wchar_t* wndClass);
    int setupWnd(int nCmdShow);
    void wndResize(WPARAM wParam, LPARAM lParam);
    void wndMove(WPARAM wParam, LPARAM lParam);
    void wndResizing(WPARAM wParam, LPARAM lParam);

private:
    HINSTANCE hInstance;
    HWND hWnd;
    std::wstring wsPath;
    bool fullysetup = false;

    int initControl();
    void setupWndLoc();
    void saveWndSize();

    static BOOL CALLBACK setFont(_In_ HWND hWnd, _In_ LPARAM lParam);
};

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#endif