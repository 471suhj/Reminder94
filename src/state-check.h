#ifndef STATECHECK_H
#define STATECHECK_H

#include <windows.h>
#include <string>

// Control numbers: available from 

// 언제든 사용하도록 지우지 말 것!!
//     DWORD e = GetLastError();
//     wchar_t buf[256];
//     FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
//                NULL, e, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), 
//                buf, (sizeof(buf) / sizeof(wchar_t)), NULL);
//     MessageBox(NULL, buf, NULL, MB_OK);

// intended to be a single-instance application.

namespace statechk {
    void ctlCreatedCheck(HWND hwnd_ctl, std::wstring wsCtlNum);
    void resetDPI(HWND hWnd);
    int cnvDPI(HWND hWnd, int intPix);
    int cnvDPI(int intPix);
    void errMsgBox(std::wstring wsErr, bool bool_Exit, bool desc=false, DWORD errnum = 0);
    bool errMsgChk(BOOL BL, std::wstring wsErr, bool bool_Exit, bool desc=true); // overloading
    bool errMsgChk(bool BL, std::wstring wsErr, bool bool_Exit, bool desc=false);

    // available at statechk_Txt.cpp
    extern wchar_t wcAppName[];
}



#endif