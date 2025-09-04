/*
 * Written by Jungwook Suh, since 2018 (RemNet), 2023 (NFSnapExp), 2025.01.25 (rem94)
 */
#include <windows.h>
#include <new>        // std::nothrow
#include <string> // std::wstring
#include <ctime> // std::time
#include <VersionHelpers.h>
#include "commparts.h" // 선언이 별도로 있는 부분이 많은 것이 이점이 있을 것이라 판단.
#include "StateCheck.h"
#include "mainwin.h"
#include "startup.h"

// error code for main.cpp: available from 2_2
// note: this version is not safe in the security perspective regarding the way mutexes are used

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    
    /*
    주의!! Message Loop 이전에는 errMsgBox(true)가 무의미함!
    */
    
    // seed should be set only once
    std::srand(std::time(0));

    WNDCLASS wcMsg = {};
    

    HWND hwndMsg = startup::createMsgWnd();
    startup::ensureSingleInstance();

    if (!SetProcessDPIAware())
        {MessageBox(NULL, L"Process가 DPIAware로 설정되지 못함.", NULL, MB_OK);}
    
    // move the creation of windows in another code. use classes and/or namespaces.
    
    // Register the main window class. do this only on startup.
    const wchar_t MAIN_WINDOWCLASS_NAME[] = L"MainWndCls";

    WNDCLASSEX wc = {};

    wc.cbSize = sizeof(WNDCLASSEX); // set this before calling GetClassInfoEx
    wc.lpfnWndProc = MainWindowProc;
    wc.hInstance = hInstance;
    wc.style = CS_DBLCLKS;
    wc.lpszClassName = MAIN_WINDOWCLASS_NAME;
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wc.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN_SML));

    RegisterClassEx(&wc);
    MessageBox(NULL, L"startup", wcAppName, MB_OK);
    // call createwindow here.
    if (!(/*createwindow*/0)){
        errMsgBox(L"2_1", true);
        // MessageBox(NULL, L"프로그램을 종료합니다.", wcAppName, MB_OK | MB_ICONSTOP);
        // false하고 따로 쓴 이유: Message Loop 이전이므로 true 가 (postquitmessage가) 무의미. 그런데 아닌 것 같음
        // PostQuitMessage(0);
        MessageBox(NULL, L"2_2", wcAppName, MB_OK);
    }

    // 단 errMsgBox(true)시 아래 코드까지 경유됨 주의.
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