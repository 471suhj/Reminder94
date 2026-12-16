#ifndef WIN_TASKS__HELPER_H
#define WIN_TASKS__HELPER_H

#include <windows.h>

namespace helper {

RTL_OSVERSIONINFOW& getOsVersion();

HMODULE getUser32(DWORD* err);

unsigned int getDpiForWindow(HWND hWnd);

}

#endif