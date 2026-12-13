#include "state-check.h"

#include <string>
#include <string_view>
#include <windows.h>
#include <WinUser.h>

#include "uiText.h"
#include "winTasks/notif.h"

// error code: CODE4, available: 3

using namespace std;

static int intDPIScale = 1;

void statechk::ctlCreatedCheck(HWND hwnd_ctl, std::wstring wsCtlNum)
{
    if (hwnd_ctl == NULL){
        std::wstring wsErrNum = L"4-1-";
        wsErrNum.append(wsCtlNum);
        notif::showErrorMessage(wsErrNum.c_str(), true);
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