#include "winTasks/registration.h"

#include <windows.h>
#include <commctrl.h>
#include "winTasks/notif.h"

// error: CODE 11, available from 2

namespace registration {

void registerControls() {
    INITCOMMONCONTROLSEX icc = {};
    icc.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icc.dwICC = ICC_STANDARD_CLASSES;    
    notif::showErrorMessageWhenApplicable(InitCommonControlsEx(&icc), L"11-1", true, true);
}

} // namespace registration