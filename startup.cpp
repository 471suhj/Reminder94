#include <string> // char_traits::length
#include <windows.h>
#include <unordered_map>
#include <queue>
#include <ctime>
#include "commparts.h"

// error code: CODE10; available: from 8

struct hWndTimeOut {
    HWND hWnd;
    time_t time;
};

struct hWndEntry {
    std::wstring wstr;
    unsigned int rand;
};

static unsigned int getExpectedVal(unsigned int uintRand);
static unsigned int getExpectedVal2(unsigned int uintRand);
static unsigned int getPathHash(std::wstring wsPath);

static std::unordered_map<HWND, struct hWndEntry> umHWndTable;
// do not use quHWndTimeOut.size. may have more items than umap.
static std::queue<struct hWndTimeOut> quHWndTimeOut; // may have more items than umap: not all items may be deleted?
static std::queue<std::wstring> quFilesToOpen;
static UINT_PTR timerID = 0;
static std::unordered_map<HWND, session> umSessions;

ATOM startup::registMsgWndCls(HINSTANCE hInstance, const wchar_t *wcClsName){
    WNDCLASS wcMsg = {};

    wcMsg.style = NULL;
    wcMsg.lpfnWndProc = startup::MsgWndProc;
    wcMsg.hInstance = hInstance;
    wcMsg.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wcMsg.lpszClassName = wcClsName;

    ATOM atmWcMsg = RegisterClass(&wcMsg);
    if (!atmWcMsg){statechk::errMsgBox(L"10-6", true);}

    return atmWcMsg;
}

HWND startup::createMsgWnd(const wchar_t* wcWndClass, HINSTANCE hInstance){
    HWND hwndMsgWnd;

    hwndMsgWnd = CreateWindowEx(
        NULL,                                 // Optional window styles.
        wcWndClass,            // Window class
        NULL, // Window text
        WS_OVERLAPPEDWINDOW,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        HWND_MESSAGE,      // Parent window
        NULL,      // Menu
        hInstance, // Instance handle
        NULL       // Additional application data
    );

    if (hwndMsgWnd == NULL)
        {return NULL;}
    return hwndMsgWnd;
}

// true if the function should open the document itself
bool startup::ensureSingleInstance(wchar_t *wcPath, HWND hWnd){
    static_assert(MAX_PATH > std::char_traits<wchar_t>::length(APP_GUID) + 2); // +2 for safety
    // static_assert(0 > std::char_traits<wchar_t>::length(wcrAppGUID) + 2);
    
    CreateMutex(NULL, TRUE, APP_GUID);
    if (GetLastError() == ERROR_ALREADY_EXISTS){
        static_assert(IS_DEBUG); // need to add mutex for control
        FILE *fp_mutex = _wfopen(L"%%appdata%%\\Comphy\\Reminder94\\file00000", L"r");
        if (!fp_mutex){
            return true;
        }
        unsigned long long lluWndClsCheck, lluWndClsMain;
        if (fscanf(fp_mutex, "%lu %llu", &lluWndClsMain, &lluWndClsCheck) != 2){
            fclose(fp_mutex);
            return true;
        }
        if (fclose(fp_mutex)){
            statechk::errMsgBox(L"10-1", false);
            return true;
        }
        static_assert(IS_DEBUG); // need to change the cryptic method
        if (lluWndClsMain != lluWndClsCheck){ // caution it is unsigned
            return true;
        }
        static_assert(sizeof(HWND) == sizeof(unsigned long long));
        // ATOM: unsigned short
        HWND hWndTarget = reinterpret_cast<HWND>(lluWndClsMain);
        if (!hWndTarget){
            statechk::errMsgBox(L"10-2", false);
            return true;
        }

        unsigned int uintRand = std::rand();
        // for security, send the verification number and compare.
        unsigned int uintExpected = getExpectedVal(uintRand);

        unsigned long long lluRandRes = SendMessage(hWndTarget, WM_SINGL_INST, 
            reinterpret_cast<WPARAM>((LPCWSTR) hWnd), reinterpret_cast<LPARAM>((char*) uintRand));

        static_assert((sizeof(long long) == 8) && (sizeof(int) == 4));
        if (((unsigned int)(lluRandRes & 0xFFFFFFFF)) != uintExpected){
            statechk::errMsgBox(L"10-4", false);
            return true;
        }

        COPYDATASTRUCT CDS;
        CDS.dwData = DATA_PATH;
        CDS.cbData = (std::wcslen(wcPath) + 1) * sizeof(wchar_t);
        CDS.lpData = wcPath; // the string should not be changed while passing
        if (!SendMessage(hWndTarget, WM_COPYDATA, reinterpret_cast<WPARAM>(hWnd), 
        reinterpret_cast<LPARAM>(&CDS))){
            statechk::errMsgBox(L"10-3", false);
            return true;
        }

        unsigned int uintRand2 = lluRandRes >> sizeof(int);
        static_assert(sizeof(int) * 2 == sizeof(long long));
        unsigned long long lluHashVal2 = getExpectedVal2(uintRand2);
        // NEED_TO_CHECK std::wstring in arg
        lluHashVal2 = lluHashVal2 | (((unsigned long long) getPathHash(std::wstring(wcPath))) << 32);
        if (!SendMessage(hWndTarget, WM_DOCOPEN, reinterpret_cast<WPARAM>(hWnd), reinterpret_cast<LPARAM>((char*)lluHashVal2))){
            return true;
        }

        MessageBox(NULL, L"The instance already exists", NULL, MB_OK);
        return false;
    }
}

static unsigned int getExpectedVal(unsigned int uintRand){
    static_assert(IS_DEBUG);
    return uintRand;
}

static unsigned int getExpectedVal2(unsigned int uintRand){
    static_assert(IS_DEBUG);
    return uintRand;
}

// 1: sender sends the rand, recv responds with calculated code and new rand
// 2: sender sends the path
// 3: sender sends the calculated code and the path hash

static LRESULT recvPath(HWND hWnd_sender, std::wstring path){
    // to use the data after SendMessage returns, it must copy the data
    // data must be treated read-only
    if (!umHWndTable.count(hWnd_sender)){return FALSE;}
    if (!(umHWndTable[hWnd_sender].wstr.empty())){
        umHWndTable.erase(hWnd_sender);
        return FALSE;
    }
    umHWndTable[hWnd_sender].wstr = path;
    return TRUE;
}

static LRESULT recvHWnd(HWND hWnd_sender, unsigned int uintRand){
    while (true){
        if (!umHWndTable.count(quHWndTimeOut.front().hWnd)){
            quHWndTimeOut.pop();
        } else if ((umHWndTable.size() > ALLOWED_HWNDS) && 
        (difftime(std::time(0), quHWndTimeOut.front().time) > ALLOWED_TIME_INTERVAL)){
            umHWndTable.erase(quHWndTimeOut.front().hWnd);
            quHWndTimeOut.pop();
        } else {
            break;
        }
    }
    if (umHWndTable.count(hWnd_sender)){
        umHWndTable.erase(hWnd_sender);
        return 0;
    } // the sender will know at copydata anyway
    struct hWndTimeOut timeout = {};
    timeout.hWnd = hWnd_sender;
    timeout.time = std::time(0);
    quHWndTimeOut.push(timeout);
    unsigned int uintRand2 = static_cast<unsigned int>(std::rand());
    umHWndTable.insert({hWnd_sender, {NULL, uintRand2}});
    return reinterpret_cast<LRESULT>((char*) ((((unsigned long long) uintRand2) << 32) | ((unsigned long long) getExpectedVal(uintRand))));
}

static LRESULT docOpenRequest(HWND hWnd_sender, unsigned int pathHash, unsigned int randRet, HWND hWnd_msg){
    if (!umHWndTable.count(hWnd_sender)) {return FALSE;}
    if (umHWndTable[hWnd_sender].wstr.empty()) {
        umHWndTable.erase(hWnd_sender);
        return FALSE;
    }
    if (randRet != getExpectedVal2(umHWndTable[hWnd_sender].rand)){
        umHWndTable.erase(hWnd_sender);
        return FALSE;
    }
    if (pathHash != getPathHash(umHWndTable[hWnd_sender].wstr)){
        umHWndTable.erase(hWnd_sender);
        return FALSE;
    }

    std::wstring wsPath = umHWndTable[hWnd_sender].wstr;
    umHWndTable.erase(hWnd_sender);
    if (!timerID){
        if (!(timerID = SetTimer(hWnd_msg, 1, USER_TIMER_MINIMUM, NULL))){
            statechk::errMsgBox(L"10-5", false);
            return FALSE;
        }
        quFilesToOpen.push(wsPath);
    }
    return TRUE;
}

static unsigned int getPathHash(std::wstring wsPath){
    unsigned int uintRet = 0;
    for (int i = 0; i < wsPath.length(); i += 2){ // OK as the last is null char
        uintRet = (((unsigned int) wsPath[i]) << 16 | wsPath[i+1]) + 33 * uintRet;
        static_assert(sizeof(wchar_t) == 2);
        static_assert(sizeof(unsigned int) == 4);
    }
    return uintRet;
}

int startup::wndClosed(HWND hWnd){

}

static int setupDocument(){

}

int startup::newDocument(std::wstring wsPath, HINSTANCE hInstance){

}

int startup::newDocument(HINSTANCE hInstance){

}

LRESULT CALLBACK startup::MsgWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    switch (uMsg){
        case WM_DESTROY:
        {
            PostQuitMessage(0);
            return 0;
        }

        case WM_COPYDATA:
        {
            HWND hwndRecv = reinterpret_cast<HWND>((char*)wParam);
            COPYDATASTRUCT *data = reinterpret_cast<COPYDATASTRUCT*>(lParam);
            if (data->dwData != DATA_PATH) {return FALSE;}
            std::wstring wsPath(reinterpret_cast<wchar_t*>(data->lpData));
            return recvPath(hwndRecv, wsPath);
        }

        case WM_SINGL_INST:
        {
            HWND hwndRecv = reinterpret_cast<HWND>((char*)wParam);
            unsigned int uintRand = reinterpret_cast<unsigned int>((char*) lParam);
            return recvHWnd(hwndRecv, uintRand);
        }

        case WM_DOCOPEN:
        {
            unsigned long long ret = reinterpret_cast<unsigned long long>((char*) lParam);
            unsigned int pathHash = (unsigned int) (ret >> 32);
            HWND hWndRecv = reinterpret_cast<HWND>((char*)wParam);
            return docOpenRequest(hWndRecv, pathHash, (unsigned int) (ret & 0xFFFF), hWnd);
        }

        case WM_TIMER:
        {
            while (!quFilesToOpen.empty()){
                newDocument(quFilesToOpen.front());
                quFilesToOpen.pop();
            }
            KillTimer(hWnd, timerID);
            return 0;
        }

        default:
        {
            return DefWindowProc(hWnd, uMsg, wParam, lParam);
        }
    }
}