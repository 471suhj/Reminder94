#ifndef MAINWIN_H
#define MAINWIN_H
#include <windows.h>

namespace startup{
    void registMainWndCls(HINSTANCE hInstance, const wchar_t *wcClsName);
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

private:
    HINSTANCE hInstance;
    HWND hWnd;
    std::wstring wsPath;

    int initControl();
};

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#endif