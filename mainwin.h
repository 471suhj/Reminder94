#ifndef MAINWIN_H
#define MAINWIN_H
#include <windows.h>

class session {
public:
    int initSession(HINSTANCE hInstance, wchar_t* wndClass, int nCmdShow);
private:
};

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#endif