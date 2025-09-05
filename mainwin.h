#ifndef MAINWIN_H
#define MAINWIN_H
#include <windows.h>

namespace startup{
    void registMainWndCls(HINSTANCE hInstance, const wchar_t *wcClsName);
}

class session {
public:
    HWND initSession(HINSTANCE hInstance, wchar_t* wndClass, int nCmdShow);
private:
};

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#endif