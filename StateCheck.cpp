#include <windows.h>
#include <WinUser.h>
#include <wingdi.h>
#include <string> //std::wstring 포함.
#include "commparts.h"

// error code: CODE4, available: 3
void statechk::ctlCreatedCheck(HWND hwnd_ctl, std::wstring wsCtlNum)
{
    if (hwnd_ctl == NULL){
        std::wstring wsErrNum = L"4-1-";
        wsErrNum.append(wsCtlNum);
        errMsgBox(wsErrNum.c_str(), true);
    }
}

//createwindowex 이후에만 사용해야함!!!
int statechk::cnvDPI(HWND hwnd_MAIN, int intPix){
    HDC hdc = GetDC(hwnd_MAIN);
    int retTmp = (intPix * GetDeviceCaps(hdc, LOGPIXELSX) / 96);
    ReleaseDC(hwnd_MAIN, hdc);
    return retTmp;
}

void statechk::errMsgBox(std::wstring wsErr, bool bool_Exit, bool desc/*=false*/, DWORD errnum/*=0*/){
    std::wstring wsBegin = arrTxt[TXT_1_ERROR1];
    wsBegin.append(wsErr);
    wsBegin.append(arrTxt[TXT_1_ERROR2]);
    if (bool_Exit){
        wsBegin.append(arrTxt[TXT_1_ERROR3]);
    }

    if (errnum){
        errnum = GetLastError();
    }
    if (desc){
        wchar_t errDesc[256];
        FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
               NULL, errnum, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), 
               errDesc, (sizeof(errDesc) / sizeof(wchar_t)), NULL);
        wsBegin.append(arrTxt[TXT_1_ERROR4]);
        wsBegin.append(errDesc);
   }

    MessageBox(NULL, wsBegin.c_str(), wcAppName, MB_OK | MB_ICONSTOP);

    if (bool_Exit){
        PostQuitMessage(0);
    }

}

bool statechk::errMsgChk(BOOL BL, std::wstring wsErr, bool bool_Exit, bool desc/*=true*/){ // overloading
    if(BL){
        return true;
    } else {
        errMsgBox(wsErr, bool_Exit, desc);
        return false;
    }
}

bool statechk::errMsgChk(bool BL, std::wstring wsErr, bool bool_Exit, bool desc/*=false*/){ // overloading
    if(BL){
        return true;
    } else {
        errMsgBox(wsErr, bool_Exit, desc);
        return false;
    }
}
