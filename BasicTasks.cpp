#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>
#include <CommCtrl.h> //  button class 포함.
#include <new>        // std::nothrow 포함.
#include <shellapi.h> // 없어도 되었으나 없어도 되는 이유 불명
#include <VersionHelpers.h>
#include <string> //std::wstring 포함.
#include <strsafe.h> // stringcchcopy
#include "StateCheck.h"
#include "BasicTasks.h" // 선언이 별도로 있는 부분이 많은 것이 이점이 있을 것이라 판단.
#include "resources.h"

int intTabWinWidth = 0;
int intTabWinHeight = 0;

// guidgen.exe에서 생성. visual studio 의 common7-tools에 있음.
// 주의: 버전별로 달라야 할 수 있음. 또한, 파일 경로 다르면 guid 달라야 한다고고 함.
// If the path must be changed, the application should remove any GUID information that was added when the existing icon was registered.
// 따라서, 이 경우 uID를 쓰도록 강제하여 다시 시도하도록 하기.
// {A77C3DAA-D340-4D91-9ED7-CF9D44DCA0DD}
static const GUID NOTIFYICON_GUID = 
{ 0xa77c3daa, 0xd340, 0x4d91, { 0x9e, 0xd7, 0xcf, 0x9d, 0x44, 0xdc, 0xa0, 0xdd } };
bool boolUseGUID = true;

void ArrangeCtl(HWND hwnd){ // createwindowex 끝나기 전에 호출되므로
// 주어진 hwnd만을 써야하며, 아직 공용 변수의 hwnd가 입력되지 않음.
      // window class를 등록해야만 함!!
    WNDCLASS wc = {};
    const wchar_t PANEL_WINDOW_CLASS_NAME[] = L"ChdWndCls1"; // 아랫줄 읽기
    const wchar_t TAB_WINDOW_CLASS_NAME[] = L"ChdWndCls2";
    wc.lpfnWndProc = PanelWindowProc;
    wc.hInstance = HI_hinstance;
    wc.lpszClassName = PANEL_WINDOW_CLASS_NAME;
    RegisterClass(&wc);
    wc.lpfnWndProc = TabWindowProc;
    wc.lpszClassName = TAB_WINDOW_CLASS_NAME;
    RegisterClass(&wc);
    
    // 언제든 사용하도록 지우지 말 것!!
//     DWORD e = GetLastError();
//     wchar_t buf[256];
// FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
//                NULL, e, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), 
//                buf, (sizeof(buf) / sizeof(wchar_t)), NULL);
//     MessageBox(NULL, buf, NULL, MB_OK);

   hwnd_ListPanel = CreateWindowEx(
         0,PANEL_WINDOW_CLASS_NAME, NULL, WS_BORDER | WS_CHILD | WS_GROUP | WS_TABSTOP | WS_VISIBLE | WS_HSCROLL,
         0, cnvDPI(hwnd, 30), 500, 500, // 주의: 1. 창 시작 전 창크기 표시금지, 2. 창 크기가 변함에 따라 지속적으로 dock 원하는 창 크기 조절 필요.
         hwnd, NULL, NULL, NULL 
     );
    ctlCreatedCheck(hwnd_ListPanel, L"1");

    INITCOMMONCONTROLSEX icce = {};
    icce.dwICC = ICC_PAGESCROLLER_CLASS;
    icce.dwSize = sizeof(INITCOMMONCONTROLSEX);
    errMsgChk(InitCommonControlsEx(&icce), L"3_1", true); // 링커 명령줄 필요. 이유 확인 필요.

    hwnd_TABS = CreateWindowEx(
        0, TAB_WINDOW_CLASS_NAME, NULL, WS_BORDER | WS_CHILD | WS_TABSTOP | WS_VISIBLE,
        0, 0, 1, 1, hwnd_PAGER_TABS, NULL, NULL, NULL);
    ctlCreatedCheck(hwnd_TABS, L"3");

    // [확인] lparam은 &없는 것 맞는지 확인.
    SendMessage(hwnd_PAGER_TABS, PGM_SETCHILD, 0, (LPARAM) hwnd_TABS);
    UpdateWindow(hwnd_TABS);
}

LRESULT CALLBACK PanelWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    switch (uMsg) // 반드시 return 0;을 쓰도록 한다!!
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // All painting occurs here, between BeginPaint and EndPaint.

        FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));

        EndPaint(hwnd, &ps);
    }
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

 LRESULT CALLBACK TabWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
//     switch (uMsg) // 반드시 return 0;을 쓰도록 한다!!
//     {
//     case WM_PAINT:
//     { // 높이가 안맞으면 안그리고 높이 바꾸게 함. 그리고 다시 그리게 시킴.
//       // 대신 그려햐 하는 부분만 그리지 말고 항상 전체를 모두 그려야 함. (배경색 제외)
//         // 1단계: 배경 색칠
//         PAINTSTRUCT ps;
//         HDC hdc = BeginPaint(hwnd, &ps);
//         FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));
        
//         // 2단계: 테두리만 그림. rcClient는 이 단계에서 측정 후 수정 금지.
//         RECT rcClient;
//         errMsgChk(GetClientRect(hwnd, &rcClient), L"3_7", false); // 사각형이 BF_ADJUST로 조정됨.
//         errMsgChk(DrawEdge(hdc, &rcClient, EDGE_SUNKEN, BF_ADJUST | BF_BOTTOMLEFT | BF_RIGHT), L"3_9", false);
//         wchar_t wsTabCaption[] = L"제목있음 많이 귓구멍"; // 메모리 관련 확인.
//         RECT rcText = rcClient;

//         // 3단계: 우선은 rcText왼쪽이 완전히 끝이라 두고 글자 사각형 범위 구함.
//         rcText.top = rcText.top + cnvDPI(2); 
//         rcText.bottom = rcText.top + DrawTextEx(hdc, wsTabCaption, sizeof(wsTabCaption), &rcClient, DT_CALCRECT | DT_SINGLELINE, NULL);
//         // (std::min) 표현 주의!!
//         rcText.right = (std::min)((rcText.left + cnvDPI(30)), rcClient.right);
//         intTabWinHeight = rcText.top + cnvDPI(5);

//         // 4단계: 높이 맞는지 확인.
//         if (rcClient.bottom != (rcText.bottom + cnvDPI(2))){
//             RECT rcTabWin;
//             // 그리기 작업이므로 (강제)종료는 사용자 마음.
//             errMsgChk(GetWindowRect(hwnd, &rcTabWin), L"3_10", false); 
//             int intDeltaHeight = (rcText.bottom + cnvDPI(2)) - rcClient.bottom; // 양수면 높이 커져야함.
//             // 업데이트 안시키고 수동으로 시킴.
//         } 

//         // 5단계: rcText를 rect의 높이 고려 옆으로 이동, 텍스트 그림.
//         {
//         int intTmpMove = ((rcText.bottom - rcText.top) / 2) + cnvDPI(2);
//         rcText.left = rcText.left + intTmpMove;
//         rcText.right = rcText.right + intTmpMove;
//         intTabWinWidth = rcText.right + intTmpMove;
//         }
//         errMsgChk(MoveWindow(hwnd, 0, 0, rcTabWin.top - intDeltaHeight, rcTabWin.bottom - rcTabWin.top + intDeltaHeight, FALSE), L"3_11", false);
//         DrawTextEx(hdc, wsTabCaption, sizeof(wsTabCaption), &rcText, DT_SINGLELINE | DT_END_ELLIPSIS | DT_LEFT | DT_TOP, NULL);
        
//         //탭 경계선 그림.
//         RECT rcTabBdr = rcClient;
//         rcTabBdr.right = rcText.left - cnvDPI(2);
//         errMsgChk(DrawEdge(hdc, &rcTabBdr, EDGE_RAISED, BF_DIAGONAL_ENDBOTTOMRIGHT | BF_FLAT | BF_MIDDLE), L"3_12", false);

            
//         SendMessage(hwnd_PAGER_TABS, PGM_RECALCSIZE, 0, 0);

//         EndPaint(hwnd, &ps);
//         UpdateWindow(hwnd);
//     }
//         return 0;
//     }
     return DefWindowProc(hwnd, uMsg, wParam, lParam);
 }


void ResizeCtl(HWND hwnd_MAIN){
    RECT RECT_WINMAIN_CLIENT = {};
        if (GetClientRect(hwnd_MAIN, &RECT_WINMAIN_CLIENT)){  // 포인터 지정 방법 오류 생김 고려 때문
            MoveWindow(hwnd_ListPanel, 0, cnvDPI(hwnd_MAIN, 30), RECT_WINMAIN_CLIENT.right, RECT_WINMAIN_CLIENT.bottom - cnvDPI(hwnd_MAIN, 30) - intTabWinHeight, TRUE);
            UpdateWindow(hwnd_TABS);
        } // the left and top members are zero   
}