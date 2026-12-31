/*
 * Written by Jungwook Suh, since 2018 (RemNet), 2023 (NFSnapExp), 2025.01.25 (rem94)
 */
#include <windows.h>
#include <string>
#include <ctime> // std::time

#include "uiText.h"
#include "settings.h"
#include "winTasks/notif.h"
#include "winTasks/registration.h"
#include "winTasks/messageWindow.h"
#include "core/sessionManager.h"
#include "winTasks/helper.h"

/* 
Minimum Required OS: Windows 8.1
*/

using namespace std;

// error code: available from CODE2-7
// NEED_TO_CHECK needs to be checked
// WHAT_TO_LEARN denotes spots for previous critical errors
// NOT designed for multi-threading, may contain atomicity problems
    // https://stackoverflow.com/questions/76038777/scale-fonts-in-common-controls-for-dpi-aware-applications

int WINAPI wWinMain(HINSTANCE hInstance, [[maybe_unused]] HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    /*
    주의!! Message Loop 이전에는 errMsgBox(true)가 무의미함!
    */

    // read settings
    settings::readSettings();

    // register common controls for use
    registration::registerControls();
    WndMainWindow::trySetProperty(hInstance);
   
    messageWindow::initialize(hInstance);

    bool isMutexSuccess = false;
    HWND otherProcessMsgWin = messageWindow::singleInstance::getOtherWindow(&isMutexSuccess);
    if (!isMutexSuccess) {
        notif::showErrorMessage(L"2-4", true);
        return 1;
    }

    if(!messageWindow::createMessageWindow(hInstance)) {
        notif::showErrorMessage(L"2-5", true);
        return 1;
    }

    wstring workingDirectory = helper::getWorkingDirectory();
    if (otherProcessMsgWin) {
        if (!messageWindow::singleInstance::passArgsToRunningProcess(otherProcessMsgWin, pCmdLine, workingDirectory.data(), nCmdShow)) {
            return 1;
        } else {
            messageWindow::terminate();
        }
    } else {
        if (!sessionManager::startSessionsWithArgs(workingDirectory, pCmdLine, nCmdShow)) {
            if (!sessionManager::newEmptySession(nCmdShow)) {
                notif::showErrorMessage(L"2-6", true);
            }
        }
    }
    
    // about showwindow: first call: supply with nCmdShow is ignored if msgwinINFO is provided, 
    // else nCmdShow should be supplied.
    // subsequent calls: can supply other values

    messageWindow::allowTermination();

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return static_cast<int>(msg.wParam);
}