#ifndef WIN_TASKS__NOTIF_H
#define WIN_TASKS__NOTIF_H

#include <string>
#include <windows.h>

namespace notif {

void showErrorMessage(std::wstring errorText, bool forceExit, bool showSystemErrMsg=false, DWORD systemErrno = 0);

bool showErrorMessageWhenApplicable(bool returnValue, std::wstring errorText, bool forceExit, bool showSystemErrMsg=true);

} // namespace notif

#endif