#include "winTasks/messageWindow.h"

#include <chrono>
#include <thread>
#include <cwchar>
#include <windows.h>
#include "resources.h"
#include "winTasks/notif.h"
#include "core/session.h"
#include "specs.h"

// error: CODE 10, available from 3

using namespace std;

namespace messageWindow {

namespace {

UINT WM_CPH_SINGLE_INST_GET_HWND_TO_SETFG = 0;
UINT WM_CPH_SINGLE_INST_GET_NCMDSHOW = 0;

constexpr ULONG_PTR DATA_SINGLE_INST_ARGS = 1;
constexpr ULONG_PTR DATA_SINGLE_INST_WORKING_DIR = 2;

void registerMessage() {
    WM_CPH_SINGLE_INST_GET_HWND_TO_SETFG = RegisterWindowMessage(L"Rem94_CPH_SINGLE_INST_GET_HWND_TO_SETFG");
    WM_CPH_SINGLE_INST_GET_NCMDSHOW = RegisterWindowMessage(L"Rem94_CPH_SINGLE_INST_GET_NCMDSHOW");
}

LRESULT onDestroy() {
    session::prepareForAppTermination();

    PostQuitMessage(0);

    return 0; // should always return zero.
}

LRESULT onCopyData_singleInstSaveWorkingDirectory([[maybe_unused]] HWND caller, [[maybe_unused]] COPYDATASTRUCT* dataInfo) {
    return TRUE;
}

LRESULT onCopyData_singleInstArgs([[maybe_unused]] HWND caller, [[maybe_unused]] COPYDATASTRUCT* dataInfo) {

    return TRUE; // should always return true
}

LRESULT onCopyData(WPARAM wParam, LPARAM lParam) {
    if (!lParam) {
        return FALSE;
    }

    COPYDATASTRUCT* dataInfo = reinterpret_cast<COPYDATASTRUCT*>(lParam);

    if (!(dataInfo->lpData)) {
        return FALSE;
    }
    
    switch (dataInfo->dwData) {
        case DATA_SINGLE_INST_WORKING_DIR:
            return onCopyData_singleInstSaveWorkingDirectory(reinterpret_cast<HWND>(wParam), dataInfo);
        case DATA_SINGLE_INST_ARGS:
            return onCopyData_singleInstArgs(reinterpret_cast<HWND>(wParam), dataInfo);
    }

    return FALSE; // should return false when unhandled
}

LRESULT onGetHWndToSetForeground(WPARAM, LPARAM) {
    WndMainWindow* window = session::getLastAccessedWindow();
    if (!window) {
        return 0;
    }

    return reinterpret_cast<LRESULT>(window->getHWnd());
}

LRESULT onSingleInstGetNCmdShow([[maybe_unused]] WPARAM wParam, [[maybe_unused]] LPARAM lParam) {
    return TRUE;
}

LRESULT CALLBACK messageWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    if (uMsg >= 0xC000) {
        if (uMsg == WM_CPH_SINGLE_INST_GET_HWND_TO_SETFG) {
            return onGetHWndToSetForeground(wParam, lParam);
        }

        if (uMsg == WM_CPH_SINGLE_INST_GET_NCMDSHOW) {
            return onSingleInstGetNCmdShow(wParam, lParam);
        }
    }

    switch (uMsg) {
        case WM_DESTROY:
            return onDestroy();
        case WM_COPYDATA:
            return onCopyData(wParam, lParam);
    }

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

bool registerMessageWindowClass(HINSTANCE hInstance) {
    WNDCLASS wndClass = {};

    wndClass.style = 0;
    wndClass.lpfnWndProc = messageWindowProc;
    wndClass.hInstance = hInstance;
    wndClass.hIcon = LoadIconW(hInstance, MAKEINTRESOURCE(RES_ICON_MAIN));
    wndClass.lpszClassName = MSG_WINDOW_CLASS_NAME;

    return static_cast<bool>(RegisterClassW(&wndClass));
}

bool createMessageWindow(HINSTANCE hInstance) {
    HWND hWndMessageWindow = CreateWindowExW(
        0,                                 // Optional window styles.
        MSG_WINDOW_CLASS_NAME,            // Window class
        NULL, // Window text
        0,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        HWND_MESSAGE,      // Parent window. HWND_MESSAGE is used to create a message-only window.
        NULL,      // Menu
        hInstance, // Instance handle
        NULL       // Additional application data
    );

    return static_cast<bool>(hWndMessageWindow);
}

} // namespace

void initialize(HINSTANCE hInstance) {
    registerMessage();

    if (!registerMessageWindowClass(hInstance)) {
        notif::showErrorMessage(L"10-1", true);
        return;
    }

    if (!createMessageWindow(hInstance)) {
        notif::showErrorMessage(L"10-2", true);
        return;
    }
}

namespace singleInstance {

HWND getOtherWindow(bool* isSuccess) {
    static_assert(MAX_PATH > sizeof(APP_GUID)/sizeof(wchar_t));
    CreateMutexW(NULL, TRUE, APP_GUID);

    DWORD err = GetLastError();

    if (!err) {
        *isSuccess = true;
        return nullptr;
    } else if (err == ERROR_ALREADY_EXISTS) {
        HWND otherWindow = nullptr;
        for (int i = 0; i < SINGLE_INSTANCE_WINDOW_WAIT_TIMES; i++) {
            otherWindow = FindWindowExW(HWND_MESSAGE, NULL, MSG_WINDOW_CLASS_NAME, NULL);
            if (otherWindow) {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(SINGLE_INSTANCE_WINDOW_WAIT_MSECONDS));
        }

        *isSuccess = static_cast<bool>(otherWindow);
        return otherWindow;
    } else {
        *isSuccess = false;
        return nullptr;
    }
}

void passArgsToRunningProcess(HWND targetHWnd, HWND myHWnd, PWSTR args, PWSTR workingDirectory, int nCmdShow) {
    int argLength = wcslen(args); // excludes null-termination

    if (argLength > 0) {

        COPYDATASTRUCT dirInfo{};
        dirInfo.dwData = DATA_SINGLE_INST_WORKING_DIR;
        dirInfo.lpData = workingDirectory;
        dirInfo.cbData = sizeof(wchar_t) * (wcslen(workingDirectory) + 1);
        
        SendMessageW(targetHWnd, WM_COPYDATA, reinterpret_cast<WPARAM>(myHWnd), reinterpret_cast<LPARAM>(&dirInfo));
        
        SendMessageW(targetHWnd, WM_CPH_SINGLE_INST_GET_NCMDSHOW, reinterpret_cast<WPARAM>(myHWnd), reinterpret_cast<LPARAM>(reinterpret_cast<void*>(nCmdShow)));

        COPYDATASTRUCT data{};
        data.dwData = DATA_SINGLE_INST_ARGS;
        data.lpData = args;
        data.cbData = sizeof(wchar_t) * (argLength + 1);

        SendMessageW(targetHWnd, WM_COPYDATA, reinterpret_cast<WPARAM>(myHWnd), reinterpret_cast<LPARAM>(&data));
    }

    HWND winHandle = reinterpret_cast<HWND>(SendMessageW(targetHWnd, WM_CPH_SINGLE_INST_GET_HWND_TO_SETFG, static_cast<WPARAM>(NULL), static_cast<LPARAM>(NULL)));

    if (winHandle) { // winHandle may be null when no window is shown yet. in that case setting foreground here is unnecessary: a window will be shown there eventually.
        SetForegroundWindow(winHandle);
    }
}

} // namespace singleInstance

} // namespace messageWindow