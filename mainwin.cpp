#include <windows.h>
#include <commctrl.h>
#include <string>
#include "commparts.h"
#include "StateCheck.h"
#include "mainwin.h"
#include "startup.h"

static void wndMainStartup(HWND);
static void wndMainResize(HWND);

int session::initSession(HINSTANCE hInstance, wchar_t* wndClass, int nCmdShow){
    // Create the window.
    HWND hwnd_MAIN = NULL;

    hwnd_MAIN = CreateWindowEx(
        0,                                 // Optional window styles.
        wndClass,            // Window class
        wcAppName, // Window text
        WS_OVERLAPPEDWINDOW,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL,      // Parent window
        LoadMenu(hInstance, MAKEINTRESOURCE(IDN_MNUMAIN)),      // Menu
        hInstance, // Instance handle
        NULL       // Additional application data
    );

    if (hwnd_MAIN == NULL)
        {return -1;}

    ShowWindow(hwnd_MAIN, nCmdShow); 


    return 0;
}

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg) // 반드시 return 0;을 쓰도록 한다!!
    {
        case WM_CREATE:
        {
            wndMainStartup(hwnd);
            return 0;
        }
        case WM_DESTROY:
        {
            PostQuitMessage(0); // not default; should not exist in non-main windows
            return 0;
        }
        case WM_SIZE:
        {
            wndMainResize(hwnd);
            return 0;
        }
        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            // All painting occurs here, between BeginPaint and EndPaint.

            FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_BACKGROUND + 1));

            EndPaint(hwnd, &ps);

            return 0;
        }

        case WM_COPYDATA:
        {
            // to use the data after SendMessage returns, it must copy the data
            // data must be treated read-only
            
            return TRUE;
        }

        case WM_SINGL_INST:
        {
            return startup::getExpectedVal(wcPath, intRand);
        }

        default:
        {
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
        }
    }
}

static void wndMainStartup(HWND hwnd){

}

static void wndMainResize(HWND hwnd){

}