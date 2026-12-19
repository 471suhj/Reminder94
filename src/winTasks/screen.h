#ifndef WIN_TASKS__SCREEN_H
#define WIN_TASKS__SCREEN_H

#include <windows.h>

namespace screen {

int applyDpiConversion(HWND hWnd, int val, bool useCached);
int reverseApplyDpiConversion(HWND hWnd, int val, bool useCached);

} // namespace screen

#endif