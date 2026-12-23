#include "core/session.h"

#include <unordered_map>
#include "settings.h"
#include "windowClasses/mainWindow.h"
#include "windowClasses/overlappedWindow.h"

using namespace std;

namespace session {

namespace {

WndMainWindow* lastAccessedWindow = nullptr;

unordered_map<WndMainWindow*, SessionInfo> sessionMap;

} // namespace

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

void onSessionInstDelete(WndOverlapped* inst) {
    WndMainWindow* instance = static_cast<WndMainWindow*>(inst);
    if (sessionMap.count(instance)) {
        sessionMap.erase(instance);
    }
}

void onWindowActivate(WndMainWindow* val) {
    lastAccessedWindow = val;
}

} // namespace session