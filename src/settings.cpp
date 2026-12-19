#include "settings.h"

#include <string>
#include <limits.h>
#include <windows.h>

#include "winTasks/notif.h"
#include "state-check.h"
#include "specs.h"

// errorcode: CODE3, available from 2

bool settings::winPosUseDefault = true;
bool settings::winPosUsed = false; // should be false only before any window is positioned
int settings::winPosX = 0;
int settings::winPosY = 0;
int settings::winWidth = 50;
int settings::winHeight = 50;
int settings::winMaxim = 0;

std::wstring settings::dirSave;

// 0x1: not enough bytes read, 0x2: unknown name, 0x3: inapproprite value

const char* settings::arrSetting[] = {
    "winPos", "saveDir",
};

void settings::mainWindow::updateSize(int width, int height) {
    winWidth = width;
    winHeight = height;
}

void settings::mainWindow::updateLocation(int x, int y) {
    winPosX = x;
    winPosY = y;
    winPosUseDefault = false;
}

void settings::mainWindow::updateWindowState(bool isMaximized) {
    winMaxim = isMaximized ? 1 : 0;
}

bool settings::mainWindow::getUseDefaultPosition() {
    return winPosUseDefault;
}

bool settings::mainWindow::getIfMaximized() {
    return winMaxim;
}

void settings::mainWindow::getSizeAndLocation(int* x, int* y, int* width, int* height) {
    *x = winPosX;
    *y = winPosY;
    *width = winWidth;
    *height = winHeight;
}

void settings::mainWindow::applyCascadeWhenNeeded() {
    if (winPosUsed) {
        winPosX += CASCADE_OFFSET;
        winPosY += CASCADE_OFFSET;
    } else {
        winPosUsed = true;
    }
    
}

static unsigned long long readWString(HANDLE handle, std::wstring* var){
    DWORD dwBytesRead = 0;
    DWORD readlength = sizeof(unsigned int);
    unsigned int val = 0; // caution: the number of characters, not bytes!!
    // val includes null character, but null is not written in the file!!
    if(!ReadFile(handle, &val, readlength, &dwBytesRead, NULL)){
        return GetLastError();
    } else if (dwBytesRead < readlength){
        return 0x100000000;
    } else if (!val) {
        return 0x300000000;
    } else {
        wchar_t wcVal[val]; // sizeof includes null-termination
        wcVal[val - 1] = L'\0';
        if (!ReadFile(handle, wcVal, sizeof(wchar_t) * (val - 1), &dwBytesRead, NULL)){
            return GetLastError();
        } else if (dwBytesRead < sizeof(wchar_t) * (val - 1)) {
            return 0x100000000;
        } else {
            (*var) = wcVal;
        }
    }
    return 0;
}

static unsigned long long writeWString(HANDLE handle, std::wstring* var){
    DWORD dwBytesWritten = 0;
    DWORD writelength = sizeof(unsigned int);
    unsigned long long lluval = var->length() + 1; // caution: the number of characters, not bytes!!
    // val includes null character, but null is not written in the file!!
    unsigned int val = lluval;
    if ((lluval > UINT_MAX) || (!lluval)) {
        val = 0;
        notif::showErrorMessage(L"3-1", false);
    }
    if(!WriteFile(handle, &val, writelength, &dwBytesWritten, NULL)){
        return GetLastError();
    } else if (dwBytesWritten < writelength){
        return 0x100000000;
    } else if (!val) {
        return 0x300000000;
    } else {
        wchar_t wcVal[val] = {};
        wcsncpy(wcVal, var->c_str(), val - 1); // sizeof includes null-termination
        if (!WriteFile(handle, wcVal, sizeof(wchar_t) * (val - 1), &dwBytesWritten, NULL)){
            return GetLastError();
        } else if (dwBytesWritten < sizeof(wchar_t) * (val - 1)) {
            return 0x100000000;
        }
    }
    return 0;
}

static unsigned long long readIntArr(HANDLE handle, int itemCnt, int** var){
    DWORD dwBytesRead = 0;
    DWORD readlength = itemCnt * sizeof(int);
    int val[itemCnt];
    if(!ReadFile(handle, val, readlength, &dwBytesRead, NULL)){
        return GetLastError();
    } else if (dwBytesRead < readlength){
        return 0x100000000;
    } else {
        for (int i = 0; i < itemCnt; i++){
            *(var[i]) = val[i];
        }
    }
    return 0;
}

static unsigned long long writeIntArr(HANDLE handle, int itemCnt, int* var){
    DWORD dwBytesWritten = 0;
    DWORD writelength = itemCnt * sizeof(int);
    if(!WriteFile(handle, var, writelength, &dwBytesWritten, NULL)){
        return GetLastError();
    } else if (dwBytesWritten < writelength){
        return 0x100000000;
    }
    return 0;
}

int settings::getSettingCnt(){
    return (sizeof(arrSetting) / sizeof(char*));
}

unsigned long long settings::readValues(HANDLE handle, char *name){
    std::string strName(name);
    if (strName.compare("winPos")){
        int *valarr[] = {&winPosX, &winPosY, &winWidth, &winHeight, &winMaxim};
        unsigned long long lluRet = readIntArr(handle, sizeof(valarr) / sizeof(int*), valarr);
        if (!lluRet){
            winPosUseDefault = false;
        }
        return lluRet;
    } else if (strName.compare("saveDir")) {
        return readWString(handle, &dirSave);
    }
    return 0x200000000;
}

unsigned long long settings::writeValues(HANDLE handle, char *name){
    std::string strName(name);
    if (strName.compare("winPos")){
        if (!winPosUseDefault){
            int valarr[] = {winPosX, winPosY, winWidth, winHeight, winMaxim};
            return writeIntArr(handle, sizeof(valarr) / sizeof(int), valarr);
        }
        return 0;
    } else if (strName.compare("saveDir")) {
        return writeWString(handle, &dirSave);
    }
    return 0x200000000;
}

void settings::readSettings(){
    // get the path for settings file
    wchar_t wcfilepath[MAX_PATH] = L"error";
    size_t szRead = 0;
    _wgetenv_s(&szRead, wcfilepath, MAX_PATH, L"APPDATA");
    std::wstring wsPath(L"\\\\?\\");
    wsPath.append(wcfilepath);
    wsPath.append(SETTINGS_SINGL_INST_FLD1);
    wsPath.append(SETTINGS_SINGL_INST_FLD2);
    wsPath.append(SETTINGS_GENERAL_FLE);

    // try to open the settings file
    HANDLE hSettings = CreateFileW(wsPath.c_str(), GENERIC_READ, 
    FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL); // write blocked to prevent corruption

    // return if settings could not be opened
    if (hSettings == INVALID_HANDLE_VALUE){
        DWORD dwErr = GetLastError();
        if ( dwErr != ERROR_FILE_NOT_FOUND){
            notif::showErrorMessage(L"3-10", false, true, dwErr);
        }
        return;
    }
    
    // check if the settings file contains app id
    unsigned long long lluID = 0;
    DWORD dwBytesRead = 0;
    if (!ReadFile(hSettings, &lluID, sizeof(unsigned long long), &dwBytesRead, NULL)){
        notif::showErrorMessage(L"3-11", false, true);
    } else if (dwBytesRead < sizeof(unsigned long long)){
        notif::showErrorMessage(L"3-13-1", false);
    } else if (lluID != APP_SETTINGSFILE_ID){
        notif::showErrorMessage(L"3-14", false);
    } else {

        // read the name of each property and load the value for each of them.
        const int intNameBytes = 20;
        while (true){
            char cItmName[intNameBytes + 1];
            cItmName[intNameBytes] = '\0';
            static_assert(sizeof(char) == 1);
            if (!ReadFile(hSettings, cItmName, intNameBytes, &dwBytesRead, NULL)){
                notif::showErrorMessage(L"3-13-2", false);
                break;
            }
            if (!dwBytesRead){
                // it is possible that this is the end of the file
                break;
            }
            if (dwBytesRead < intNameBytes){
                notif::showErrorMessage(L"3-12-1", false);
                break;
            }

            unsigned long long lluRet = settings::readValues(hSettings, cItmName);
            if(lluRet & 0xFFFFFFFF){
                notif::showErrorMessage(L"3-12-2", false, true, (DWORD) (lluRet & 0xFFFFFFFF));
                break;
            } else if (lluRet){
                notif::showErrorMessage(L"3-12-3", false);
                break;
            }
        }
    }

    if (!CloseHandle(hSettings)){
        notif::showErrorMessage(L"3-12-4", false, true);
    }
}

void settings::saveSettings(){
    wchar_t wcfilepath[MAX_PATH] = L"error";
    size_t szRead = 0;
    _wgetenv_s(&szRead, wcfilepath, MAX_PATH, L"APPDATA");
    std::wstring wsPath(L"\\\\?\\");
    wsPath.append(wcfilepath);
    wsPath.append(SETTINGS_SINGL_INST_FLD1);
    CreateDirectoryW(wsPath.c_str(), NULL);
    wsPath.append(SETTINGS_SINGL_INST_FLD2);
    CreateDirectoryW(wsPath.c_str(), NULL);
    wsPath.append(SETTINGS_GENERAL_FLE);

    HANDLE hSettings = CreateFileW(wsPath.c_str(), GENERIC_WRITE, 
    0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hSettings == INVALID_HANDLE_VALUE){
        DWORD dwErr = GetLastError();
        if (dwErr != ERROR_FILE_NOT_FOUND){
            notif::showErrorMessage(L"3-15-8", false, true, dwErr);
        }
    } else {
        unsigned long long lluID = APP_SETTINGSFILE_ID;
        DWORD dwBytesRead = 0;
        if (!WriteFile(hSettings, &lluID, sizeof(unsigned long long), &dwBytesRead, NULL)){
            notif::showErrorMessage(L"3-15-1", false, true);
        } else if (dwBytesRead < sizeof(unsigned long long)){
            notif::showErrorMessage(L"3-15-2", false);
        } else {
            int intSetCnt = settings::getSettingCnt();
            DWORD nameBytes = 20;
            for (int i = 0; i < intSetCnt; i++){
                char cItmName[nameBytes + 1] = {0};
                strncpy(cItmName, settings::arrSetting[i], nameBytes);
                static_assert(sizeof(char) == 1);
                if (!WriteFile(hSettings, cItmName, nameBytes, &dwBytesRead, NULL)){
                    notif::showErrorMessage(L"3-15-3", false);
                    continue;
                }
                if (dwBytesRead < nameBytes){
                    notif::showErrorMessage(L"3-15-4", false);
                    continue;
                }

                unsigned long long lluRet = settings::writeValues(hSettings, cItmName);
                if(lluRet & 0xFFFFFFFF){
                    notif::showErrorMessage(L"3-15-5", false, true, (DWORD) (lluRet & 0xFFFFFFFF));
                } else if (lluRet){
                    notif::showErrorMessage(L"3-15-6", false);
                }
            }
        }
        if (!CloseHandle(hSettings)){
            notif::showErrorMessage(L"3-15-7", false, true);
        }
    }
}