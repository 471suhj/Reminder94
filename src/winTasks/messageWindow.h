#ifndef WIN_TASKS__MESSAGE_WINDOW_H
#define WIN_TASKS__MESSAGE_WINDOW_H

#include <windows.h>

namespace messageWindow {

void initialize(HINSTANCE hInstance);

namespace singleInstance {

HWND getOtherWindow(bool *isSuccess);

} // namespace singleInstance

} // namespace messageWindow

#endif