#include <windows.h>
#include <WinUser.h>
#include <wingdi.h>
#include <string> //std::wstring 포함.
#include "commparts.h"

// error code: CODE4, available: 3

wchar_t statechk::wcAppName[] = L"ComphyCat Reminder";

void statechk::ctlCreatedCheck(HWND hwnd_ctl, std::wstring wsCtlNum)
{
    if (hwnd_ctl == NULL){
        std::wstring wsErrNum = L"4-1_";
        wsErrNum.append(wsCtlNum);
        errMsgBox(wsErrNum.c_str(), true);
    }
}

void statechk::ptrNullCheck(void *ptr)
{
    if (ptr == NULL)
    {
        errMsgBox(L"4-2", false);
    }
}

//createwindowex 이후에만 사용해야함!!!
int statechk::cnvDPI(HWND hwnd_MAIN, int intPix){
    HDC hdc = GetDC(hwnd_MAIN);
    int retTmp = (intPix * GetDeviceCaps(hdc, LOGPIXELSX) / 96);
    ReleaseDC(hwnd_MAIN, hdc);
    return retTmp;
}

void statechk::errMsgBox(std::wstring wsErr, bool bool_Exit)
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

bool statechk::errMsgChk(BOOL BL, std::wstring wsErr, bool bool_Exit){ // overloading
    if(BL){
        return true;
    } else {
        errMsgBox(wsErr, bool_Exit);
        return false;
    }
}

bool statechk::errMsgChk(bool BL, std::wstring wsErr, bool bool_Exit){ // overloading
    if(BL){
        return true;
    } else {
        errMsgBox(wsErr, bool_Exit);
        return false;
    }
}