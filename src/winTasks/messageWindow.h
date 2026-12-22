#ifndef WIN_TASKS__MESSAGE_WINDOW_H
#define WIN_TASKS__MESSAGE_WINDOW_H

#include <windows.h>

namespace messageWindow {

void initialize(HINSTANCE hInstance);

namespace singleInstance {

HWND getOtherWindow(bool *isSuccess);

void passArgsToRunningProcess(HWND targetHWnd, HWND myHWnd, PWSTR args, PWSTR workingDirectory, int nCmdShow);

} // namespace singleInstance

} // namespace messageWindow

#endif