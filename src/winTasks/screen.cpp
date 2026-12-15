#include "winTasks/screen.h"

#include <windows.h>
#include "winTasks/helper.h"

namespace screen {

unsigned int applyDpiConversion(HWND hWnd, unsigned int val, bool useCached) {
    static unsigned int cachedDpiValue = 0;
    static HWND cachedDpiWindow = nullptr;

    if (!useCached || hWnd != cachedDpiWindow) {
        cachedDpiWindow = hWnd;
        cachedDpiValue = helper::getDpiForWindow(hWnd);
    }

    return ((val * cachedDpiValue) / 96);
}

    
} // namespace screen