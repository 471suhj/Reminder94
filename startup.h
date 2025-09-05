#ifndef STARTUP_H
#define STARTUP_H
#include <windows.h>

#define ALLOWED_HWNDS 50 // allowed # of unresponded hwnd hashes
// kept short as it doesnt matter unless the # of unresponded file exceeds ALLOWED_HWNDS
#define ALLOWED_TIME_INTERVAL 30 // allowed time in seconds until unresponded hwnd hashes are deleted
#define DATA_PATH 51 // ensures that COPYDATA contains file path in the data part
#define WM_SINGL_INST (WM_USER + 10) // should only be used within the window class
#define WM_DOCOPEN (WM_USER + 11)


namespace startup {
    HWND createMsgWnd(const wchar_t* wcWndClass, HINSTANCE hInstance);
    void ensureSingleInstance(wchar_t *wcPath, HWND hWnd);

    int wndClosed();

    int newDocument(std::wstring wsPath);
    int newDocument();

    LRESULT CALLBACK MsgWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
}

#endif