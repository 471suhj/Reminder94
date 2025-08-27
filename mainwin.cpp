#include <windows.h>
#include <commctrl.h>
#include <string>
#include "commparts.h"
#include "StateCheck.h"
#include "mainwin.h"

static void wndMainStartup(HWND);
static void wndMainResize(HWND);

    int initSession(){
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
                PostQuitMessage(0);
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