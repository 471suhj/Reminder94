#include "winTasks/helper.h"

#include <windows.h>
#include "notif.h"

// error: CODE 9, available from 2

extern "C" {
NTSYSAPI NTSTATUS NTAPI RtlGetVersion(IN OUT PRTL_OSVERSIONINFOW lpVersionInformation);
}

namespace helper {
    
RTL_OSVERSIONINFOW& getOsVersion() {
    static bool isFetched = false;
    static RTL_OSVERSIONINFOW vi{};
    
    if(!isFetched) {
        vi.dwOSVersionInfoSize = sizeof(RTL_OSVERSIONINFOW);
        RtlGetVersion(&vi);
        isFetched = true;
    }

    return vi;
}

// may return NULL: it is the caller's responsibility to show error and optionally terminate
// err may be NULL
HMODULE getNtdll(DWORD* err) {
    static bool isFetched = false;
    static HMODULE hMod = nullptr;
    
    if (!isFetched) {
        hMod = GetModuleHandle(L"ntdll.dll");
        if (hMod) {
            isFetched = true;
        } else if (err) {
            (*err) = GetLastError();
        }
    }

    return hMod;
}

unsigned int getDpiForWindow(HWND hWnd) {
    static bool isFetched = false;
    static bool alwaysUseFallback = true;
    static UINT (*func)(HWND) = nullptr;

    if (!isFetched) {
        RTL_OSVERSIONINFOW& vi = helper::getOsVersion();

        if (vi.dwMajorVersion < 10 || /*(vi.dwMajorVersion == 10 && vi.dwMinorVersion < 0) (unsigned < 0 is always false)||*/ (vi.dwMajorVersion == 10 && vi.dwMinorVersion == 0 && vi.dwBuildNumber < 1607)) {
            alwaysUseFallback = true;
        } else {
            DWORD errFetchingDll;
            HMODULE ntdll = getNtdll(&errFetchingDll);
            if (!ntdll) {
                alwaysUseFallback = true;
                notif::showErrorMessage(L"9-1", false, true, errFetchingDll);
            } else {
                func = reinterpret_cast<UINT (*)(HWND)>(reinterpret_cast<void*>(GetProcAddress(ntdll, "GetDpiForWindow")));
                if (!func) {
                    alwaysUseFallback = true;
                    notif::showErrorMessage(L"9-2", false, true, GetLastError());
                }
            }
        }

        isFetched = true;
    }

    if (alwaysUseFallback) {
        const HDC hdc = GetDC(hWnd);
    
        int ret = GetDeviceCaps(hdc, LOGPIXELSX);

        ReleaseDC(hWnd, hdc);
        if (ret < 0) {
            return 0;
        }
        return ret;
    }

    return func(hWnd);
}

} // namespace helper
