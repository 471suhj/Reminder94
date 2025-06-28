#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>
#include <WinUser.h>
#include <wingdi.h>
#include <string> //std::wstring 포함.
#include "commparts.h" // 선언이 별도로 있는 부분이 많은 것이 이점이 있을 것이라 판단.
#include "StateCheck.h"

wchar_t wcAppName[] = L"CDCAT94 - Reminder";

void ctlCreatedCheck(HWND hwnd_ctl, std::wstring wsCtlNum)
{
    if (hwnd_ctl == NULL){
        std::wstring wsErrNum = L"4_1_";
        wsErrNum.append(wsCtlNum);
        errMsgBox(wsErrNum.c_str(), true);
    }
}

void ptrNullCheck(void *ptr)
{
    if (ptr == NULL)
    {
        errMsgBox(L"4_2", false);
    }
}

//createwindowex 이후에만 사용해야함!!!
int cnvDPI(HWND hwnd_MAIN, int intPix){
    HDC hdc = GetDC(hwnd_MAIN);
    int retTmp = (intPix * GetDeviceCaps(hdc, LOGPIXELSX) / 96);
    ReleaseDC(hwnd_MAIN, hdc);
    return retTmp;
}

void errMsgBox(std::wstring wsErr, bool bool_Exit)
{
    std::wstring wsBegin = L"오류가 발생했습니다. (";
    std::wstring wsEnd = L")";
    std::wstring wsExit = L" 프로그램을 종료합니다.";
    if (bool_Exit){
        wsEnd.append(wsExit);
        wsBegin.append(wsErr);
        wsBegin.append(wsEnd);
        MessageBox(NULL, wsBegin.c_str(), wcAppName, MB_OK | MB_ICONSTOP);
        PostQuitMessage(0);
    } else {
        wsBegin.append(wsErr);
        wsBegin.append(wsEnd);
        MessageBox(NULL, wsBegin.c_str(), wcAppName, MB_OK | MB_ICONSTOP);
    }
}

bool errMsgChk(BOOL BL, std::wstring wsErr, bool bool_Exit){ // overloading
    if(BL){
        return true;
    } else {
        errMsgBox(wsErr, bool_Exit);
        return false;
    }
}

bool errMsgChk(bool BL, std::wstring wsErr, bool bool_Exit){ // overloading
    if(BL){
        return true;
    } else {
        errMsgBox(wsErr, bool_Exit);
        return false;
    }
}