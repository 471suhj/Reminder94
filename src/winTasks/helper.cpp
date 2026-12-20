#include "winTasks/helper.h"

#include <windows.h>
#include "winTasks/notif.h"
#include "winTasks/handle.h"

// error: CODE 9, available from 2

extern "C" {
NTSYSAPI NTSTATUS NTAPI RtlGetVersion(IN OUT PRTL_OSVERSIONINFOW lpVersionInformation);
}

namespace helper {
    
namespace {

constexpr DWORD WIN100_1607 = 14393;

template<typename F>
F getProcedure(HMODULE module, DWORD errFetchingModule, const char* functionName, DWORD major, DWORD minor, DWORD build) {
    RTL_OSVERSIONINFOW& vi = helper::getOsVersion();

    if (vi.dwMajorVersion < major || (vi.dwMajorVersion == major && vi.dwMinorVersion < minor) || (vi.dwMajorVersion == major && vi.dwMinorVersion == minor && vi.dwBuildNumber < build)) {
        return nullptr;
    }

    if (!module) {
        notif::showErrorMessage(L"9-1", false, true, errFetchingModule);
        return nullptr;
    }

    F func = reinterpret_cast<F>(reinterpret_cast<void*>(GetProcAddress(module, functionName)));
    if (!func) {
        notif::showErrorMessage(L"9-2", false, true, GetLastError());
        return nullptr;
    }

    return func;
}

} // namespace
    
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
HMODULE getUser32(DWORD* err) {
    static bool isFetched = false;
    static HMODULE hMod = nullptr;
    
    if (!isFetched) {
        hMod = GetModuleHandleW(L"user32.dll");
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
    static GetDpiForWindowType func = nullptr;

    if (!isFetched) {

        DWORD errFetchingModule = 0;
        HMODULE module = getUser32(&errFetchingModule);
        func = getProcedure<GetDpiForWindowType>(module, errFetchingModule, "GetDpiForWindow", 10, 0, WIN100_1607);

        alwaysUseFallback = !func;
        
        isFetched = true;
    }

    if (alwaysUseFallback) {
        HDCHandle hdcHandle(hWnd);
    
        int ret = GetDeviceCaps(hdcHandle.value(), LOGPIXELSX);

        hdcHandle.tryRelease();
        if (ret < 0) {
            return 0;
        }
        return ret;
    }

    return func(hWnd);
}

BOOL systemParametersInfoForDpi(UINT uiAction,UINT uiParam,PVOID pvParam,UINT fWinIni, UINT dpi) {
    static bool isFetched = false;
    static bool alwaysUseFallback = true;
    static SystemParametersInfoForDpiType func = nullptr;

    if (!isFetched) {

        DWORD errFetchingModule = 0;
        HMODULE module = getUser32(&errFetchingModule);
        func = getProcedure<SystemParametersInfoForDpiType>(module, errFetchingModule, "SystemParametersInfoForDpi", 10, 0, WIN100_1607);

        alwaysUseFallback = !func;
        
        isFetched = true;
    }

    if (alwaysUseFallback) {
        return SystemParametersInfoW(uiAction, uiParam, pvParam, fWinIni);
    }

    return func(uiAction, uiParam, pvParam, fWinIni, dpi);
}

} // namespace helper
