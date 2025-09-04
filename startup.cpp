#include <string> // char_traits::length
#include <windows.h>
#include "commparts.h"
#include "startup.h"
#include "versioninfo.h"
#include "StateCheck.h"


// error code: 10s; available: since 5

HWND startup::createMsgWnd(){
    HWND hwndMsgWnd;
    
    return hwndMsgWnd;
}

void startup::ensureSingleInstance(wchar_t *wcPath, HWND hWnd){
    static_assert(MAX_PATH > std::char_traits<wchar_t>::length(APP_GUID) + 2); // +2 for safety
    // static_assert(0 > std::char_traits<wchar_t>::length(wcrAppGUID) + 2);
    
    CreateMutex(NULL, TRUE, APP_GUID);
    if (GetLastError() == ERROR_ALREADY_EXISTS){
        FILE *fp = _wfopen(L"%%appdata%%\\Comphy\\Reminder94\\file00000", L"r");
        if (!fp){
            return;
        }
        unsigned short huWndClsCheck;
        unsigned short huWndClsMain;
        if (fscanf(fp, "%hu %hu", &huWndClsMain, &huWndClsCheck) != 2){
            fclose(fp);
            return;
        }
        if (fclose(fp)){
            errMsgBox(L"10-1", false);
            return;
        }
        static_assert(IS_DEBUG); // need to change the cryptic method
        if (huWndClsMain != huWndClsCheck){ // caution it is unsigned
            return;
        }
        unsigned long long lluWndCls = huWndClsMain;
        static_assert(sizeof(ATOM) == sizeof(unsigned short));
        // ATOM: unsigned short
        COPYDATASTRUCT CDS;
        CDS.dwData = DATA_PATH;
        CDS.cbData = (std::wcslen(wcPath) + 1) * sizeof(wchar_t);
        CDS.lpData = wcPath; // the string should not be changed while passing
        HWND hWndTarget = FindWindow(reinterpret_cast<LPCWSTR>(huWndClsMain), NULL);
        if (!hWndTarget){
            errMsgBox(L"10-2", false);
            return;
        }
        if (SendMessage(hWndTarget, WM_COPYDATA, reinterpret_cast<WPARAM>(hWnd), 
        reinterpret_cast<LPARAM>(&CDS)) == FALSE){
            errMsgBox(L"10-3", false);
            return;
        }
        int intRand = std::rand();
        // for security, send the verification number and compare. involves file path for verification
        // the receiver needs to consider the hWnd as well, to substitute atomicity vulnerabilities
        long long llExpected = startup::getExpectedVal(wcPath, intRand);

        if (SendMessage(hWndTarget, WM_SINGL_INST, reinterpret_cast<WPARAM>((LPCWSTR) huWndClsMain), 
        reinterpret_cast<LPARAM>((int*) intRand)) == llExpected){
            errMsgBox(L"10-4", false);
            return;
        }

        MessageBox(NULL, L"The instance already exists", NULL, MB_OK);
        PostQuitMessage(0); // works even without message loop for some reason
    }
}

long long startup::getExpectedVal(wchar_t* wcPath, int intRand){
    unsigned long long lluRet = 0;
    unsigned int duRand = 0;
    static_assert(sizeof(unsigned long long) == 8);
    static_assert(sizeof(wchar_t) == 2);
    for (int i = 0; i < std::wcslen(wcPath); i+= 2){ // +=2 doesn't matter: the last is 0 anyway, wcPath is trusted: did not use wcsnlen_s
        lluRet = (wcPath[i] << 1) + wcPath[i+1] + lluRet * 33;
    }
    static_assert(IS_DEBUG);
    duRand = intRand;
    lluRet = lluRet << 4 + duRand;
    return lluRet;
}