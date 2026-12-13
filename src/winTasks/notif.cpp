#include "winTasks/notif.h"

#include <windows.h>
#include <string>
#include <string_view>

#include "uiText.h"
#include "specs.h"

// error: CODE 5, available from 1

using namespace std;

namespace notif {

void showErrorMessage(wstring errorText, bool forceExit, bool showSystemErrMsg/*=false*/, DWORD systemErrno/*=0*/){
    wstring message = uiText::getTextPtr(UiText::StateChkErrMsg1) + errorText + uiText::getTextPtr(UiText::StateChkErrMsg2);
    
    if (forceExit) {
        message += uiText::getTextPtr(UiText::StateChkErrMsg3);
    }

    if (showSystemErrMsg){
        if (!systemErrno) {
            systemErrno = GetLastError();
        }

        wchar_t errorBuffer[256] = {};
        FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
               NULL, systemErrno, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), 
               errorBuffer, (sizeof(errorBuffer) / sizeof(wchar_t)), NULL);

        message += uiText::getTextPtr(UiText::StateChkErrMsg4);
        message += errorBuffer;
   }


    MessageBox(NULL, message.c_str(), APP_NAME, MB_OK | MB_ICONSTOP);

    if (forceExit){
        PostQuitMessage(0);
    }

}

bool showErrorMessageWhenApplicable(bool returnValue, wstring errorText, bool forceExit, bool showSystemErrMsg/*=true*/){
    if(returnValue){
        return true;
    } else {
        showErrorMessage(errorText, forceExit, showSystemErrMsg);
        return false;
    }
}

}