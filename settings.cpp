#include <string>
#include <limits.h>
#include <windows.h>
#include "settings.h"
#include "StateCheck.h"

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

static unsigned long long readWString(HANDLE handle, std::wstring* var){
    DWORD dwBytesRead = 0;
    int readlength = sizeof(unsigned int);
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
    int writelength = sizeof(unsigned int);
    unsigned long long lluval = var->length() + 1; // caution: the number of characters, not bytes!!
    // val includes null character, but null is not written in the file!!
    unsigned int val = lluval;
    if ((lluval > UINT_MAX) || (!lluval)) {
        val = 0;
        statechk::errMsgBox(L"3-1", false);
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
    int readlength = itemCnt * sizeof(int);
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
    int writelength = itemCnt * sizeof(int);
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