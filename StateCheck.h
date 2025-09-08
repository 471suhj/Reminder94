#ifndef STATECHECK_H
#define STATECHECK_H

#include <windows.h>
#include <string>

/* 
Minimum Required OS: Windows 8.1
Other info regarding Supported Environments:
setprocessdpiaware: Windows Vista or higher

Note: -comctl32 is necessary for compilation without error.
*/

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
    int cnvDPI(HWND hwnd_MAIN, int intPix);
    void errMsgBox(std::wstring wsErr, bool bool_Exit, bool desc=false, DWORD errnum = 0);
    bool errMsgChk(BOOL BL, std::wstring wsErr, bool bool_Exit); // overloading
    bool errMsgChk(bool BL, std::wstring wsErr, bool bool_Exit);

    // available at statechk_Txt.cpp
    extern wchar_t wcAppName[];
}

namespace startup {
    void setTxt();
}
    extern const wchar_t* arrTxt[];

#define TXT_MAX_CNT 120
// winmain, startup, statecheck
#define TXT_1_DPIAWARE 100
#define TXT_1_ERROR1 101
#define TXT_1_ERROR2 102
#define TXT_1_ERROR3 103
#define TXT_1_ERROR4 104



#endif