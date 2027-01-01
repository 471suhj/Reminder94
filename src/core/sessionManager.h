#ifndef CORE__SESSION_MANAGER_H
#define CORE__SESSION_MANAGER_H

#include <string>
#include <string_view>
#include "windowClasses/wndMain.h"

namespace sessionManager {

namespace callbacks {

void onSessionInstDelete(WndMain* instance);

void onWindowActivate(WndMain* val);

} // namespace callbacks

bool startSessionsWithArgs(const std::wstring workingDirectory, const std::wstring args, int nCmdShow);
bool newSessionWithPath(std::wstring_view workingDirectory, std::wstring_view subPath, int nCmdShow);
bool newEmptySession(int nCmdShow);

void prepareForAppTermination();

WndMain* getLastAccessedWindow();

} // namespace sessionManager

#endif