#ifndef CORE__SESSION_H
#define CORE__SESSION_H

#include "windowClasses/mainWindow.h"

struct SessionInfo {
    const wchar_t* filePath;
    const wchar_t* fileName;
};

namespace session {

void prepareForAppTermination();

WndMainWindow* getLastAccessedWindow();
void onSessionInstDelete(WndOverlapped* inst);
void onWindowActivate(WndMainWindow* val);

} // namespace session

#endif