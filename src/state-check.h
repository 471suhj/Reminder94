#ifndef STATECHECK_H
#define STATECHECK_H

#include <windows.h>
#include <string>

namespace statechk {
    void ctlCreatedCheck(HWND hwnd_ctl, std::wstring wsCtlNum);
    void resetDPI(HWND hWnd);
    int cnvDPI(HWND hWnd, int intPix);
    int cnvDPI(int intPix);
}



#endif