/*
 * Written by Jungwook Suh, since 2018 (RemNet), 2023 (NFSnapExp), 2025.01.25 (rem94)
 */
#include <windows.h>
#include <new>        // std::nothrow
#include <string> // std::wstring
#include <ctime> // std::time
#include <VersionHelpers.h>
#include "commparts.h" // 선언이 별도로 있는 부분이 많은 것이 이점이 있을 것이라 판단.

// error code: available from CODE2-5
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

    WNDCLASS wcMsg = {};

    const wchar_t MSG_WNDCLASS_NAME[] = L"MsgWndCls";
    wcMsg.style = NULL;
    wcMsg.lpfnWndProc = startup::MsgWndProc;
    wcMsg.hInstance = hInstance;
    wcMsg.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wcMsg.lpszClassName = MSG_WNDCLASS_NAME;

    ATOM atmWcMsg = RegisterClass(&wcMsg);
    if (!atmWcMsg){statechk::errMsgBox(L"2-3", true);}

    HWND hwndMsg = startup::createMsgWnd(MSG_WNDCLASS_NAME, hInstance);
    if (!hwndMsg) {statechk::errMsgBox(L"2-4", true);}

    startup::ensureSingleInstance();

    // move the creation of windows in another code. use classes and/or namespaces.
    
    // Register the main window class. do this only on startup.
    const wchar_t MAIN_WINDOWCLASS_NAME[] = L"MainWndCls";

    WNDCLASSEX wcMain = {};

    wcMain.cbSize = sizeof(WNDCLASSEX); // set this before calling GetClassInfoEx
    wcMain.lpfnWndProc = MainWindowProc;
    wcMain.hInstance = hInstance;
    wcMain.style = CS_DBLCLKS;
    wcMain.lpszClassName = MAIN_WINDOWCLASS_NAME;
    wcMain.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wcMain.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN_SML));
    wcMain.hCursor = LoadCursor(hInstance, IDC_ARROW);

    RegisterClassEx(&wcMain);
    MessageBox(NULL, L"startup", statechk::wcAppName, MB_OK);

    if (!startup::newDocument()){
        statechk::errMsgBox(L"2-1", true);
        // MessageBox(NULL, L"프로그램을 종료합니다.", wcAppName, MB_OK | MB_ICONSTOP);
        // false하고 따로 쓴 이유: Message Loop 이전이므로 true 가 (postquitmessage가) 무의미. 그런데 아닌 것 같음
        // PostQuitMessage(0);
        MessageBox(NULL, L"2-2", statechk::wcAppName, MB_OK);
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