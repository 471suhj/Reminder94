#ifndef CORE__SESSION_MANAGER_H
#define CORE__SESSION_MANAGER_H

#include <string>
#include <string_view>
#include "windowClasses/mainWindow.h"

namespace sessionManager {

namespace callbacks {

void onSessionInstDelete(WndMainWindow* instance);

void onWindowActivate(WndMainWindow* val);

} // namespace callbacks

bool startSessionsWithArgs(const std::wstring workingDirectory, const std::wstring args, int nCmdShow);
bool newSessionWithPath(std::wstring_view workingDirectory, std::wstring_view subPath, int nCmdShow);
bool newEmptySession(int nCmdShow);

void prepareForAppTermination();

WndMainWindow* getLastAccessedWindow();

} // namespace sessionManager

#endif