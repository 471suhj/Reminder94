#include "state-check.h"

#include <string>
#include <string_view>
#include <windows.h>
#include <WinUser.h>
#include <wingdi.h>

#include "uitext.h"
#include "specs.h"

// error code: CODE4, available: 3

using namespace std;

static int intDPIScale = 1;

void statechk::ctlCreatedCheck(HWND hwnd_ctl, std::wstring wsCtlNum)
{
    if (hwnd_ctl == NULL){
        std::wstring wsErrNum = L"4-1-";
        wsErrNum.append(wsCtlNum);
        errMsgBox(wsErrNum.c_str(), true);
    }
}

void statechk::resetDPI(HWND hWnd){
    HDC hdc = GetDC(hWnd);
    intDPIScale = GetDeviceCaps(hdc, LOGPIXELSX) / 96;
    ReleaseDC(hWnd, hdc);
}

int statechk::cnvDPI(HWND hWnd, int intPix){ // overload
    HDC hdc = GetDC(hWnd);
    int retTmp = (intPix * GetDeviceCaps(hdc, LOGPIXELSX) / 96);
    ReleaseDC(hWnd, hdc);
    return retTmp;
}

int statechk::cnvDPI(int intPix){ // overload
    return intPix * intDPIScale;
}

void statechk::errMsgBox(std::wstring wsErr, bool bool_Exit, bool desc/*=false*/, DWORD errnum/*=0*/){
    wstring wsBegin = uiText::getTextPtr(UiText::StateChkErrMsg1);
    wsBegin.append(wsErr);
    wsBegin.append(uiText::getTextPtr(UiText::StateChkErrMsg2));
    if (bool_Exit){
        wsBegin.append(uiText::getTextPtr(UiText::StateChkErrMsg3));
    }

    if (errnum){
        errnum = GetLastError();
    }
    if (desc){
        wchar_t errDesc[256];
        FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
               NULL, errnum, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), 
               errDesc, (sizeof(errDesc) / sizeof(wchar_t)), NULL);
        wsBegin.append(uiText::getTextPtr(UiText::StateChkErrMsg4));
        wsBegin.append(errDesc);
   }

    MessageBox(NULL, wsBegin.c_str(), APP_NAME, MB_OK | MB_ICONSTOP);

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
