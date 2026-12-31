#include "winTasks/messageWindow.h"

#include <chrono>
#include <thread>
#include <cwchar>
#include <utility>
#include <queue>
#include <array>
#include <windows.h>
#include "resources.h"
#include "winTasks/notif.h"
#include "core/sessionManager.h"
#include "specs.h"

// error: CODE 10, available from 5

using namespace std;

namespace messageWindow {

namespace {

HWND hWndMessageWindow = nullptr;

bool isTerminationAllowed = false;
bool isTerminationPending = false;

UINT WM_CPH_SINGLE_INST_GET_HWND_TO_SETFG = 0;
UINT WM_CPH_SINGLE_INST_GET_NCMDSHOW = 0;

enum: ULONG_PTR {
    DATA_SINGLE_INST_ARGS = 1,
    DATA_SINGLE_INST_WORKING_DIR,
};

enum: UINT {
    WMA_FILEQUEUE_READY = WM_APP,
};

namespace singleInstance_ {

struct SingleInstanceRequest {
    bool isOccupied = false;
    HWND hWnd = nullptr;
    wstring workingDirectory;
    wstring args;
    int nCmdShow = 0;
    chrono::time_point<chrono::system_clock> requestTime;
};

array<SingleInstanceRequest, SINGLE_INSTANCE_REQUEST_ORIGIN_COUNT> singleInstanceRequest = {};
queue<SingleInstanceRequest> fileOpenQueue;

LRESULT onCopyData_saveWorkingDirectory(HWND caller, COPYDATASTRUCT* dataInfo) {
    int indexToUse = -1;
    for (size_t i = 0; i < singleInstanceRequest.size(); i++) {
        SingleInstanceRequest& requestCell = singleInstanceRequest[i];
        if (requestCell.isOccupied && requestCell.hWnd == caller) {
            indexToUse = i;
            break;
        }

        if (indexToUse >= 0) {
            continue;
        }

        if (!requestCell.isOccupied || (requestCell.requestTime + chrono::seconds(SINGLE_INSTANCE_REQUEST_TIMEOUT_SECONDS) < chrono::system_clock::now())) {
            indexToUse = i; // do not break: same hWnd takes higher precedence.
        }
    }
    
    if (indexToUse < 0) {
        return FALSE;
    }
    
    SingleInstanceRequest& requestStruct = singleInstanceRequest[indexToUse];
    requestStruct.isOccupied = true;
    requestStruct.hWnd = caller;
    requestStruct.requestTime = chrono::system_clock::now();
    requestStruct.workingDirectory = move(wstring(reinterpret_cast<wchar_t*>(dataInfo->lpData), (dataInfo->cbData)/sizeof(wchar_t) - 1));
    requestStruct.args = L"";
    requestStruct.nCmdShow = SW_NORMAL;

    return TRUE;
}

LRESULT onCopyData_args(HWND caller, COPYDATASTRUCT* dataInfo) {
    for (size_t i = 0; i < singleInstanceRequest.size(); i++) {
        SingleInstanceRequest& request = singleInstanceRequest[i];
        if (request.isOccupied && request.hWnd == caller) {
            request.args = move(wstring(reinterpret_cast<wchar_t*>(dataInfo->lpData), (dataInfo->cbData)/sizeof(wchar_t) - 1));
            fileOpenQueue.push(request);
            PostMessageW(hWndMessageWindow, WMA_FILEQUEUE_READY, reinterpret_cast<WPARAM>(nullptr), reinterpret_cast<LPARAM>(nullptr));
            request.isOccupied = false;
            return TRUE;
        }
    }

    return FALSE; // should always return true
}

LRESULT onGetNCmdShow(WPARAM wParam, LPARAM lParam) {
    HWND caller = reinterpret_cast<HWND>(wParam);
    int nCmdShow = static_cast<int>(lParam);

    for (size_t i = 0; i < singleInstanceRequest.size(); i++) {
        if (singleInstanceRequest[i].isOccupied && singleInstanceRequest[i].hWnd == caller) {
            singleInstanceRequest[i].nCmdShow = nCmdShow;
        }
    }

    return TRUE;
}

LRESULT onFileQueueReady(WPARAM, LPARAM) {
    static bool isUnderProcess = false;
    if (isUnderProcess) {
        return TRUE;
    }
    isUnderProcess = true;

    while (!fileOpenQueue.empty()) {
        SingleInstanceRequest& request = fileOpenQueue.front();

        sessionManager::startSessionsWithArgs(request.workingDirectory, request.args, request.nCmdShow);

        fileOpenQueue.pop();
    }

    isUnderProcess = false;

    return TRUE;
}

} // namespace singleInstance_


namespace callbacks {

LRESULT onDestroy() {
    sessionManager::prepareForAppTermination();

    PostQuitMessage(0);

    return 0; // should always return zero.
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
            return singleInstance_::onCopyData_saveWorkingDirectory(reinterpret_cast<HWND>(wParam), dataInfo);
        case DATA_SINGLE_INST_ARGS:
            return singleInstance_::onCopyData_args(reinterpret_cast<HWND>(wParam), dataInfo);
    }

    return FALSE; // should return false when unhandled
}

LRESULT onGetHWndToSetForeground(WPARAM, LPARAM) {
    WndMainWindow* window = sessionManager::getLastAccessedWindow();
    if (!window) {
        return 0;
    }

    return reinterpret_cast<LRESULT>(window->getHWnd());
}

LRESULT CALLBACK messageWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    if (uMsg >= 0xC000) {
        if (uMsg == WM_CPH_SINGLE_INST_GET_HWND_TO_SETFG) {
            return onGetHWndToSetForeground(wParam, lParam);
        }

        if (uMsg == WM_CPH_SINGLE_INST_GET_NCMDSHOW) {
            return singleInstance_::onGetNCmdShow(wParam, lParam);
        }
    }

    switch (uMsg) {
        case WM_DESTROY:
            return onDestroy();
        case WM_COPYDATA:
            return onCopyData(wParam, lParam);
        case WMA_FILEQUEUE_READY:
            return singleInstance_::onFileQueueReady(wParam, lParam);
    }

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

} // namespace callbacks

void registerMessage() {
    WM_CPH_SINGLE_INST_GET_HWND_TO_SETFG = RegisterWindowMessage(L"Rem94_CPH_SINGLE_INST_GET_HWND_TO_SETFG");
    WM_CPH_SINGLE_INST_GET_NCMDSHOW = RegisterWindowMessage(L"Rem94_CPH_SINGLE_INST_GET_NCMDSHOW");
}


bool registerMessageWindowClass(HINSTANCE hInstance) {
    WNDCLASS wndClass = {};

    wndClass.style = 0;
    wndClass.lpfnWndProc = callbacks::messageWindowProc;
    wndClass.hInstance = hInstance;
    wndClass.hIcon = LoadIconW(hInstance, MAKEINTRESOURCE(RES_ICON_MAIN));
    wndClass.lpszClassName = MSG_WINDOW_CLASS_NAME;

    return static_cast<bool>(RegisterClassW(&wndClass));
}

} // namespace

void initialize(HINSTANCE hInstance) {
    registerMessage();

    if (!registerMessageWindowClass(hInstance)) {
        notif::showErrorMessage(L"10-1", true);
        return;
    }
}

HWND createMessageWindow(HINSTANCE hInstance) {
    hWndMessageWindow = CreateWindowExW(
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

    return hWndMessageWindow;
}

void allowTermination() {
    isTerminationAllowed = true;
    if (isTerminationPending) {
        terminate();
    }
}

void terminate() {
    if (!isTerminationAllowed) {
        isTerminationPending = true;
        return;
    }
    
    if (!hWndMessageWindow) {
        notif::showErrorMessage(L"10-4", false);
        PostQuitMessage(0);
        return;
    }

    DestroyWindow(hWndMessageWindow);
}

namespace singleInstance {

HWND getOtherWindow(bool* isSuccess) {
    static_assert(MAX_PATH > sizeof(APP_GUID)/sizeof(wchar_t));
    HANDLE appMutex = CreateMutexW(NULL, TRUE, APP_GUID);

    DWORD err = GetLastError();

    if (!appMutex) {
        *isSuccess = false;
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

        *isSuccess = !static_cast<bool>(otherWindow);
        return otherWindow;
    } else {
        *isSuccess = true;
        return nullptr;
    }
}

bool passArgsToRunningProcess(HWND targetHWnd, PWSTR args, PWSTR workingDirectory, int nCmdShow) {
    int argLength = wcslen(args); // excludes null-termination
    if (!hWndMessageWindow) {
        notif::showErrorMessage(L"10-3", true);
        return false;
    }

    if (argLength > 0) {

        COPYDATASTRUCT dirInfo{};
        dirInfo.dwData = DATA_SINGLE_INST_WORKING_DIR;
        dirInfo.lpData = workingDirectory;
        dirInfo.cbData = sizeof(wchar_t) * (wcslen(workingDirectory) + 1);
        
        SendMessageW(targetHWnd, WM_COPYDATA, reinterpret_cast<WPARAM>(hWndMessageWindow), reinterpret_cast<LPARAM>(&dirInfo));
        
        SendMessageW(targetHWnd, WM_CPH_SINGLE_INST_GET_NCMDSHOW, reinterpret_cast<WPARAM>(hWndMessageWindow), static_cast<LPARAM>(nCmdShow));

        COPYDATASTRUCT data{};
        data.dwData = DATA_SINGLE_INST_ARGS;
        data.lpData = args;
        data.cbData = sizeof(wchar_t) * (argLength + 1);

        SendMessageW(targetHWnd, WM_COPYDATA, reinterpret_cast<WPARAM>(hWndMessageWindow), reinterpret_cast<LPARAM>(&data));
    }

    HWND winHandle = reinterpret_cast<HWND>(SendMessageW(targetHWnd, WM_CPH_SINGLE_INST_GET_HWND_TO_SETFG, static_cast<WPARAM>(NULL), static_cast<LPARAM>(NULL)));

    if (winHandle) { // winHandle may be null when no window is shown yet. in that case setting foreground here is unnecessary: a window will be shown there eventually.
        SetForegroundWindow(winHandle);
    }

    return true;
}

} // namespace singleInstance

} // namespace messageWindow