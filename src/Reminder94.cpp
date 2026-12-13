/*
 * Written by Jungwook Suh, since 2018 (RemNet), 2023 (NFSnapExp), 2025.01.25 (rem94)
 */
#include <windows.h>
#include <new>        // std::nothrow
#include <string> // std::wstring
#include <ctime> // std::time
#include <VersionHelpers.h>
#include <commctrl.h>
#include "commparts.h"
#include "uitext.h"

/* 
Minimum Required OS: Windows 8.1
Note: -comctl32 is necessary for compilation without error.
*/

// error code for files: available from CODE5 excluding CODE10
// error code: available from CODE2-4
// NEED_TO_CHECK needs to be checked
// WHAT_TO_LEARN denotes spots for previous critical errors
// NOT designed for multi-threading, may contain atomicity problems
    // https://stackoverflow.com/questions/76038777/scale-fonts-in-common-controls-for-dpi-aware-applications

int WINAPI wWinMain(HINSTANCE hInstance, [[maybe_unused]] HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    /*
    주의!! Message Loop 이전에는 errMsgBox(true)가 무의미함!
    */

    // set ui text values
    uitext::setTxt();

    // read settings
    settings::readSettings();

    // set the seed. seed should be set only once
    std::srand(std::time(0));

    // register custom window messages to the operating system
    msgwin::setMessages();

    // register common controls for use
    msgwin::registControls();
   
    // register message window class
    msgwin::registMsgWndCls(hInstance);

    // create message window for use before single instance checking
    HWND hWndMsg = msgwin::createMsgWnd(hInstance);
    statechk::errMsgChk(hWndMsg, L"2-2", true, false);

    // update dpi status
    statechk::resetDPI(hWndMsg);

    // Register the main window class. do this only on msgwin.
    mainwin::registMainWndCls(hInstance); // mainwin.cpp

    int intArgCnt = 0;
    LPWSTR *argv = CommandLineToArgvW(pCmdLine, &intArgCnt); // must be freed manually with LocalFree
    if (!pCmdLine[0]) {
        intArgCnt = 0;
    }

    // try to open files if any exist
    bool boolAnyFileOpened = false;
    for (int i = 0; i < intArgCnt; i++){
        if (argv[i][0] == L'-'){
            // deal with modes
        } else if (msgwin::ensureSingleInstance(argv[i], hWndMsg, nCmdShow)){ // need to open it myself; careful: one process must end before starting another.
            if (msgwin::newDocument(argv[i], hInstance, msgwin::wcMainWndCls, nCmdShow)){
                boolAnyFileOpened = true;
            }
        } else { // when the open request was sent to another process
            boolAnyFileOpened = true;
        }
    }

    LocalFree(argv); // as the result of CommandLineToArgvW must be freed with LocalFree

    // show an empty screen if no file was open and no process is already running
    if (!boolAnyFileOpened){
        if (msgwin::ensureSingleInstance(NULL, hWndMsg, nCmdShow)){
            if(!msgwin::newDocument(hInstance, msgwin::wcMainWndCls, nCmdShow)){
                statechk::errMsgBox(L"2-1", true);
            }
        }
    }

    msgwin::closeIfEmpty();
    
    // about showwindow: first call: supply with nCmdShow is ignored if msgwinINFO is provided, 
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