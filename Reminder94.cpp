/*
 * Written by Jungwook Suh, since 2018 (RemNet), 2023 (NFSnapExp), 2025.01.25 (rem94)
 */
#include <windows.h>
#include <new>        // std::nothrow
#include <string> // std::wstring
#include <ctime> // std::time
#include <VersionHelpers.h>
#include <commctrl.h>
#include "commparts.h" // 선언이 별도로 있는 부분이 많은 것이 이점이 있을 것이라 판단.

/* 
Minimum Required OS: Windows 8.1
Note: -comctl32 is necessary for compilation without error.
*/

// error code for files: available from CODE5 excluding CODE10
// error code: available from CODE2-4
// NEED_TO_CHECK needs to be checked
// WHAT_TO_LEARN denotes spots for previous critical errors
// NOT designed for multi-threading, may contain atomicity problems

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    startup::setTxt();
    /*
    주의!! Message Loop 이전에는 errMsgBox(true)가 무의미함!
    */
    //if (!SetProcessDPIAware())
    //    {MessageBox(NULL, arrTxt[TXT_1_DPIAWARE], NULL, MB_OK);}
    // https://stackoverflow.com/questions/76038777/scale-fonts-in-common-controls-for-dpi-aware-applications

    startup::setHInstance(hInstance);
    startup::readSettings();
    // seed should be set only once
    std::srand(std::time(0));
    startup::setMessages();
    startup::registControls();
   
    startup::registMsgWndCls(hInstance);
    HWND hWndMsg = startup::createMsgWnd(hInstance);
    statechk::errMsgChk(hWndMsg, L"2-2", true, false);
    statechk::resetDPI(hWndMsg);

    startup::registMainWndCls(hInstance); // mainwin.cpp

    int intArgCnt = 0;
    LPWSTR *argv = CommandLineToArgvW(pCmdLine, &intArgCnt); // must be freed manually with LocalFree
    if (!pCmdLine[0]) {intArgCnt = 0;}
    bool boolSuccessOpening = false;

    for (int i = 0; i < intArgCnt; i++){
        if (argv[i][0] == L'-'){
            // deal with modes
        } else if (startup::ensureSingleInstance(argv[i], hWndMsg, nCmdShow)){ // need to open it myself; careful: one process must end before starting another.
            if (startup::newDocument(argv[i], hInstance, startup::wcMainWndCls, nCmdShow)){
                boolSuccessOpening = true;
            }
        } else {
            boolSuccessOpening = true;
        }
    }

    LocalFree(argv);

    // Register the main window class. do this only on startup.

    if (!boolSuccessOpening){
        if (startup::ensureSingleInstance(NULL, hWndMsg, nCmdShow)){
            if(!startup::newDocument(hInstance, startup::wcMainWndCls, nCmdShow)){
                statechk::errMsgBox(L"2-1", true);
            }
        } 
    }

    startup::checkIfNoneOpen();
    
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