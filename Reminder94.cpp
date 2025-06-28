/*
 * Written by Jungwook Suh, since 2018 (RemNet), 2023 (NFSnapExp), 2025.01.25 (Rem94)
 */

// Error Codes: Not available up to 3_12

//Note: -comctl32 is necessary for compilation without error.
//Note: 버전별로 guid 달라야 할 수 있음.
//tray 관련 기존 코드는 호환성 등의 이유로 모두 삭제해야 함.

// intended to be a single-instance application.
//

/* 
Minimum Required OS: Windows 8.1
Other info regarding Supported Environments:
setprocessdpiaware: Windows Vista or higher
*/

#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>
#include <commctrl.h> // button class
#include <new>        // std::nothrow
#include <string> // std::wstring
#include <VersionHelpers.h>
#include "StateCheck.h"
#include "basicTasks.h" // 선언이 별도로 있는 부분이 많은 것이 이점이 있을 것이라 판단.
#include "resources.h"

HINSTANCE HI_hinstance = NULL;
HWND hwnd_ListPanel{NULL};
HWND hwnd_PAGER_TABS{NULL};
HWND hwnd_TABS{NULL};
//std::wstring wsAppName = L"에잇쓰 반복 알림";

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
HWND hwnd_MAIN = NULL;
    
    /*
    주의!! Message Loop 이전에는 errMsgBox(true)가 무의미함!
    */
    
    HI_hinstance = hInstance;
    
    if (!SetProcessDPIAware())
     MessageBox(NULL, L"Process가 DPIAware로 설정되지 못함.", NULL, MB_OK);

    // Register the main window class.
    const wchar_t MAIN_WINDOW_CLASS_NAME[] = L"MainWndCls";

    WNDCLASS wc = {};

    wc.lpfnWndProc = MainWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = MAIN_WINDOW_CLASS_NAME;

    RegisterClass(&wc);

    // Create the window.

    hwnd_MAIN = CreateWindowEx(
        WS_EX_TOOLWINDOW,                                 // Optional window styles.
        MAIN_WINDOW_CLASS_NAME,            // Window class
        wcAppName, // Window text
        WS_OVERLAPPEDWINDOW,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL,      // Parent window
        NULL,      // Menu
        hInstance, // Instance handle
        NULL       // Additional application data
    );

    if (hwnd_MAIN == NULL)
    {
        errMsgBox(L"2_1", false);
        MessageBox(NULL, L"프로그램을 종료합니다.", wcAppName, MB_OK | MB_ICONSTOP);
        // false하고 따로 쓴 이유: Message Loop 이전이므로 true 가 (postquitmessage가) 무의미.
        return 0;
    }

    // 단 errMsgBox(true)시 아래 코드까지 경유됨 주의.
    ShowWindow(hwnd_MAIN, nCmdShow);

    // Run the message loop.

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg) // 반드시 return 0;을 쓰도록 한다!!
    {
    case WM_CREATE:
    {
        ArrangeCtl(hwnd);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_SIZE:
        ResizeCtl(hwnd);
        return 0;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // All painting occurs here, between BeginPaint and EndPaint.

        FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_BACKGROUND + 1));

        EndPaint(hwnd, &ps);
    }
        return 0;
    case WM_COMMAND:
    {
        return CommandRespond(hwnd, uMsg, wParam, lParam);
    }