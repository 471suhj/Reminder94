#include "winTasks/screen.h"

#include <windows.h>
#include <climits>
#include "winTasks/helper.h"

using namespace std;

namespace screen {

namespace {

int getDpi(HWND hWnd, bool useCached) {
    static int cachedDpiValue = 0;
    static HWND cachedDpiWindow = nullptr;

    if (!useCached || hWnd != cachedDpiWindow) {
        cachedDpiWindow = hWnd;
        cachedDpiValue = static_cast<int>(helper::getDpiForWindow(hWnd));
        if (cachedDpiValue < 0) {
            cachedDpiValue = INT_MAX;
        }
    }

    return cachedDpiValue;
}

} // namespace

// should not be unsigned: the coordinate value may be negative
int applyDpiConversion(HWND hWnd, int val, bool useCached) {
    return MulDiv(val, getDpi(hWnd, useCached), 96);
}

// should not be unsigned: the coordinate value may be negative
int reverseApplyDpiConversion(HWND hWnd, int val, bool useCached) {
    return MulDiv(val, 96, getDpi(hWnd, useCached));
}

    
} // namespace screen