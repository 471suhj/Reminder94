/*
 * Written by Jungwook Suh, since 2018 (RemNet), 2023 (NFSnapExp), 2025.01.25 (rem94)
 */
#include <windows.h>
#include <new>        // std::nothrow
#include <string> // std::wstring
#include <VersionHelpers.h>
#include "commparts.h" // 선언이 별도로 있는 부분이 많은 것이 이점이 있을 것이라 판단.
#include "StateCheck.h"
#include "mainwin.h"

// error code for main.cpp: available from 2_2
// note: this version is not safe in the security perspective regarding the way mutexes are used


int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
HWND hwnd_MAIN = NULL;
    
    /*
    주의!! Message Loop 이전에는 errMsgBox(true)가 무의미함!
    */
    
    if (!SetProcessDPIAware())
        MessageBox(NULL, L"Process가 DPIAware로 설정되지 못함.", NULL, MB_OK);
    
    // move the initialization of windows in another code. use classes and/or namespaces.
    
    // Register the main window class.
    const wchar_t MAIN_WINDOW_CLASS_NAME[] = L"MainWndCls";

    WNDCLASSEX wc = {};

    wc.cbSize = sizeof(WNDCLASSEX); // set this before calling GetClassInfoEx
    wc.lpfnWndProc = MainWindowProc;
    wc.hInstance = hInstance;
    wc.style = CS_DBLCLKS;
    wc.lpszClassName = MAIN_WINDOW_CLASS_NAME;
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wc.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN_SML));

    RegisterClassEx(&wc);

    // Create the window.

    hwnd_MAIN = CreateWindowEx(
        0,                                 // Optional window styles.
        MAIN_WINDOW_CLASS_NAME,            // Window class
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
    {
        errMsgBox(L"2_1", false);
        MessageBox(NULL, L"프로그램을 종료합니다.", wcAppName, MB_OK | MB_ICONSTOP);
        // false하고 따로 쓴 이유: Message Loop 이전이므로 true 가 (postquitmessage가) 무의미.
        return 0;
    }

    // 단 errMsgBox(true)시 아래 코드까지 경유됨 주의.
    ShowWindow(hwnd_MAIN, nCmdShow); 
    // about showwindow: first call: supply with nCmdShow is ignored if STARTUPINFO is provided, 
    // else nCmdShow should be supplied.
    // subsequent calls: can supply other values

    // Run the message loop.

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}