#ifndef WIN_TASKS__MESSAGE_WINDOW_H
#define WIN_TASKS__MESSAGE_WINDOW_H

#include <windows.h>

namespace messageWindow {

void initialize(HINSTANCE hInstance);
HWND createMessageWindow(HINSTANCE hInstance);
void allowTermination();
void terminate();

namespace singleInstance {

HWND getOtherWindow(bool *isSuccess);

bool passArgsToRunningProcess(HWND targetHWnd, PWSTR args, PWSTR workingDirectory, int nCmdShow);

} // namespace singleInstance

} // namespace messageWindow

#endif