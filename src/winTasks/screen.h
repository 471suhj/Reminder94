#ifndef WIN_TASKS__SCREEN_H
#define WIN_TASKS__SCREEN_H

#include <windows.h>

namespace screen {

unsigned int applyDpiConversion(HWND hWnd, unsigned int val, bool useCached);


} // namespace screen

#endif