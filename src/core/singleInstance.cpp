#include "core/singleInstance.h"

#include <windows.h>
#include "specs.h"

namespace singleInstance {

HWND getOtherWindow(bool* isSuccess) {
    static_assert(MAX_PATH > sizeof(APP_GUID)/sizeof(wchar_t));
    CreateMutexW(NULL, TRUE, APP_GUID);

    DWORD err = GetLastError();

    if (!err) {
        *isSuccess = true;
        return nullptr;
    } else if (err == ERROR_ALREADY_EXISTS) {
        HWND otherWindow = FindWindowExW(HWND_MESSAGE, NULL, MSG_WINDOW_CLASS_NAME, NULL);

        *isSuccess = static_cast<bool>(otherWindow);
        return otherWindow;
    } else {
        *isSuccess = false;
        return nullptr;
    }
}

} // namespace singleInstance