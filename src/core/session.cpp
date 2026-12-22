#include "core/session.h"

#include "settings.h"

namespace session {

namespace {

void* lastAccessedWindow = nullptr;

} // namespace

void prepareForAppTermination() {
    settings::saveSettings();
}

void* getLastAccessedWindow() {
    return lastAccessedWindow;
}

void setLastAccessedWindow(void* val) {
    lastAccessedWindow = val;
}

} // namespace session