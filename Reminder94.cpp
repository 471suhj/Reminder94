/*
 * Written by Jungwook Suh, since 2018 (RemNet), 2023 (NFSnapExp), 2025.01.25 (rem94)
 */
#include <windows.h>
#include <new>        // std::nothrow
#include <string> // std::wstring
#include <ctime> // std::time
#include <VersionHelpers.h>
#include "commparts.h" // 선언이 별도로 있는 부분이 많은 것이 이점이 있을 것이라 판단.

// error code: available from CODE2-3
// NEED_TO_CHECK needs to be checked
// NOT designed for multi-threading, may contain atomicity problems

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    
    /*
    주의!! Message Loop 이전에는 errMsgBox(true)가 무의미함!
    */
    
    if (!SetProcessDPIAware())
        {MessageBox(NULL, L"Process가 DPIAware로 설정되지 못함.", NULL, MB_OK);}

    // seed should be set only once
    std::srand(std::time(0));

    const wchar_t MSG_WNDCLASS_NAME[] = L"MsgWndCls";

    startup::registMsgWndCls(hInstance, MSG_WNDCLASS_NAME);
    HWND hWndMsg = startup::createMsgWnd(MSG_WNDCLASS_NAME, hInstance);
    if (!hWndMsg) {statechk::errMsgBox(L"2-2", true);}

    const wchar_t MAIN_WINDOWCLASS_NAME[] = L"MainWndCls";

    startup::registMainWndCls(hInstance, MAIN_WINDOWCLASS_NAME);

    int intArgCnt = 0;
    LPWSTR *argv = CommandLineToArgvW(pCmdLine, &intArgCnt);
    bool boolSuccessOpening = false;

    for (int i = 1; i < intArgCnt; i++){
        if (argv[i][0] = L'-'){
            // deal with modes
        } else if (startup::ensureSingleInstance(argv[i], hWndMsg)){ // need to open it myself; careful: one process must end before starting another.
            MessageBox(NULL, L"startup", statechk::wcAppName, MB_OK);
            if (startup::newDocument(argv[i], hInstance)){
                boolSuccessOpening = true;
            }
        } else {
            boolSuccessOpening = true;
        }
    }

    // Register the main window class. do this only on startup.

    if ((!boolSuccessOpening) && (!startup::newDocument(hInstance))){
        statechk::errMsgBox(L"2-1", true);
    }

    // 단 errMsgBox(true)시 아래 코드까지 경유됨 주의.
    // about showwindow: first call: supply with nCmdShow is ignored if STARTUPINFO is provided, 
    // else nCmdShow should be supplied.
    // subsequent calls: can supply other values

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}