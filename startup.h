#ifndef STARTUP_H
#define STARTUP_H
#include <windows.h>

#define DATA_PATH 51

namespace startup {
    HWND createMsgWnd();
    void ensureSingleInstance(wchar_t *wcPath, HWND hWnd);
    long long getExpectedVal(wchar_t* wcPath, int intRand);
}

#endif