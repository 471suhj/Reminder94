#ifndef MAINWIN_H
#define MAINWIN_H
#include <windows.h>

class mainwin {
public:
    mainwin(HINSTANCE hInstance);
    mainwin(HINSTANCE hInstance, std::wstring wsPath);
    mainwin(const mainwin& mw) = delete;
    const mainwin& operator=(const mainwin& mw) = delete;
    ~mainwin();
    
    static void registMainWndCls(HINSTANCE hInstance);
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