#ifndef WIN_TASKS__HELPER_H
#define WIN_TASKS__HELPER_H

#include <string>
#include <windows.h>

namespace helper {

RTL_OSVERSIONINFOW& getOsVersion();

using GetDpiForWindowType = UINT (WINAPI *)(HWND);
using SystemParametersInfoForDpiType = WINBOOL (WINAPI *)(UINT uiAction,UINT uiParam,PVOID pvParam,UINT fWinIni, UINT dpi);

HMODULE getUser32(DWORD* err);

unsigned int getDpiForWindow(HWND hWnd);

BOOL systemParametersInfoForDpi(UINT uiAction,UINT uiParam,PVOID pvParam,UINT fWinIni, UINT dpi);

std::wstring getWorkingDirectory();

}

#endif