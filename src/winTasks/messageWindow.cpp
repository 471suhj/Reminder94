#include "winTasks/messageWindow.h"

#include <chrono>
#include <thread>
#include <windows.h>
#include "resources.h"
#include "winTasks/notif.h"
#include "core/session.h"
#include "specs.h"

// error: CODE 10, available from 3

namespace messageWindow {

namespace {

UINT WM_CPH_SINGL_INST = 0;
UINT WM_CPH_DOCOPEN = 0;
UINT WM_CPH_GET_FOCUS = 0;

void registerMessage() {
    WM_CPH_SINGL_INST = RegisterWindowMessage(L"Rem94_CPH_SINGL_INST");
    WM_CPH_DOCOPEN = RegisterWindowMessage(L"Rem94_CPH_DOCOPEN");
    WM_CPH_GET_FOCUS = RegisterWindowMessage(L"Rem94_CPH_GET_FOCUS");
}

LRESULT onDestroy() {
    session::prepareForAppTermination();

    PostQuitMessage(0);

    return 0; // should always return zero.
}

LRESULT CALLBACK messageWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    switch (uMsg) {
        case WM_DESTROY:
            return onDestroy();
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

} // namespace singleInstance

} // namespace messageWindow