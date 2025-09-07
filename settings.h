#ifndef SETTINGS_H
#define SETTINGS_H

#include <windows.h>
#include <string>

namespace settings {
    unsigned long long readValues(HANDLE handle, char *name);
    unsigned long long writeValues(HANDLE handle, char *name);
    int getSettingCnt();

    extern const char *arrSetting[];

    extern bool winPosUseDefault = true;
    extern int winPosX;
    extern int winPosY;
    extern int winWidth;
    extern int winHeight;

    extern std::wstring dirSave;
}

#endif