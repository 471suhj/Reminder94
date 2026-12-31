#include "core/sessionManager.h"

#include <unordered_map>
#include <string>
#include <string_view>
#include <pathcch.h>
#include "settings.h"
#include "windowClasses/mainWindow.h"
#include "windowClasses/overlappedWindow.h"
#include "core/session.h"
#include "winTasks/handle.h"
#include "winTasks/notif.h"
#include "winTasks/messageWindow.h"
#include "uiText.h"

// error: CODE 12, available from 2

using namespace std;

namespace sessionManager {

namespace {

WndMainWindow* lastAccessedWindow = nullptr;

unordered_map<WndMainWindow*, Session*> sessionMap;

wstring getTemporaryDocumentName() {
    static unsigned int counter = 0;

    counter++;
    wstring docName(uiText::getText(UiText::SessionTemporaryDocumentName));
    return docName + to_wstring(counter);
}

bool insertSession(Session* newSession) {

    if (!newSession->initialize()) {
        delete newSession; // warning: session MUST NOT be deleted if it is put into the sessionMap: sessionMap will delete if in that case.
        return false;
    }
    
    if (newSession && newSession->getWindow()) {
        sessionMap.insert({newSession->getWindow(), newSession});
    } else {
        if (newSession) {
            delete newSession;
        }
        return false;
    }

    return true;
}

} // namespace

namespace callbacks {

void onSessionInstDelete(WndMainWindow* instance) {
    if (sessionMap.count(instance)) {
        Session* session = sessionMap[instance];
        sessionMap.erase(instance);
        delete session;
    }

    if (sessionMap.empty()) {
        messageWindow::terminate();
    }
}

void onWindowActivate(WndMainWindow* val) {
    lastAccessedWindow = val;
}

} // namespace callbacks

// false when no documents were open with this operation
bool startSessionsWithArgs(const wstring workingDirectory, const wstring args, int nCmdShow) {
    bool newSessionStarted = false;

    int argC = 0;
    if (args.length() <= 0) { // CommandLineToArgvW returns the path to the current executable file when the parameter is an empty string
        return false;
    }
    LocalFreeHandle<LPWSTR*> parsedArgs;
    *(parsedArgs.ptr()) = CommandLineToArgvW(args.data(), &argC);

    for (int i = 0; i < argC; i++) {
        LPWSTR arg = parsedArgs.value()[i];

        if (arg[0] == L'-') {
            continue;
        }

        newSessionStarted = newSessionWithPath(workingDirectory, arg, nCmdShow) || newSessionStarted;
    }
    
    return newSessionStarted;
}

bool newSessionWithPath(wstring_view workingDirectory, wstring_view subPath, int nCmdShow) {
    LocalFreeHandle<wchar_t*> combinedPath;
    HRESULT pathCombinedResult = PathAllocCombine(workingDirectory.data(), subPath.data(), PATHCCH_ALLOW_LONG_PATHS, combinedPath.ptr());
    if (pathCombinedResult != S_OK) {
        notif::showErrorMessage(L"12-1-" + to_wstring(pathCombinedResult), false);
        return false;
    }

    wstring finalPath(combinedPath.value());
    size_t fileNameLocation = finalPath.find_last_of(L'\\');
    if (fileNameLocation == finalPath.npos) {
        fileNameLocation = finalPath.find_last_of(L'/');
    }

    wstring fileName;
    if (fileNameLocation != finalPath.npos) {
        fileName = finalPath.substr(fileNameLocation + 1);
    }

    Session* newSession = new (nothrow) Session(finalPath, fileName, nCmdShow);

    return insertSession(newSession);
}

bool newEmptySession(int nCmdShow) {
    Session* newSession = new (nothrow) Session(getTemporaryDocumentName(), nCmdShow);

    return insertSession(newSession);
}

void prepareForAppTermination() {
    settings::saveSettings();
}

WndMainWindow* getLastAccessedWindow() {
    if (!sessionMap.count(lastAccessedWindow)) {
        if (sessionMap.begin() != sessionMap.end()) {
            return sessionMap.begin()->first;
        } else {
            return nullptr;
        }
    }

    return lastAccessedWindow;
}

} // namespace sessionManager