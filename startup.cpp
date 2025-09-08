#include <string> // char_traits::length
#include <windows.h>
#include <unordered_map>
#include <queue>
#include <ctime>
#include <stdexcept>
#include <commctrl.h>
#include "commparts.h"

// extra caution: deleting class mainwin objects
// error code: CODE10; available: from 16

const wchar_t *startup::wcMainWndCls = L"MainWndCls";
const wchar_t *startup::wcMsgWndCls = L"MsgWndCls";
static bool boolDocOpened = true; // turns to false only with checkIfNoneOpen

struct hWndTimeOut {
    HWND hWnd;
    time_t time;
};

struct hWndEntry {
    std::wstring wstr;
    unsigned int rand;
    int nCmdShow;
};

struct openlist{
    std::wstring path;
    int nCmdShow;
};

static unsigned int getExpectedVal(unsigned int uintRand);
static unsigned int getExpectedVal2(unsigned int uintRand);
static unsigned int getPathHash(std::wstring wsPath);

static HINSTANCE startup_hInstance = 0; // for inevitable purposes only
UINT WM_CPH_SINGL_INST = 0;
UINT WM_CPH_DOCOPEN = 0;
UINT WM_CPH_GET_FOCUS = 0;

static std::unordered_map<HWND, struct hWndEntry> umHWndPre;
// do not use quHWndTimeOut.size. may have more items than umap.
static std::queue<struct hWndTimeOut> quHWndTimeOut; // may have more items than umap: not all items may be deleted?
static std::queue<struct openlist> quFilesToOpen;
static UINT_PTR timerID = 0;
static std::unordered_map<HWND, mainwin*> umOpenDocs;
static bool boolCreatedMutex = false;
static HWND hWnd_MsgWnd = NULL;


void startup::setHInstance(HINSTANCE hInstance){
    startup_hInstance = hInstance;
}

void startup::setMessages(){
    WM_CPH_SINGL_INST = RegisterWindowMessage(L"Rem94_CPH_SINGL_INST");
    WM_CPH_DOCOPEN = RegisterWindowMessage(L"Rem94_CPH_CPH_DOCOPEN");
    WM_CPH_GET_FOCUS = RegisterWindowMessage(L"Rem94_GET_FOCUS");
}

void startup::registControls(){
    INITCOMMONCONTROLSEX icc = {};
    icc.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icc.dwICC = ICC_STANDARD_CLASSES;    
    statechk::errMsgChk(InitCommonControlsEx(&icc), L"2-3", true, true);
}

mainwin* startup::getMainWin(HWND hWnd){
    if (!umOpenDocs.count(hWnd)){
        throw std::range_error("invalid hWnd");
    }
    return umOpenDocs[hWnd];
}

void startup::checkIfNoneOpen(){
    if (umOpenDocs.empty()){
        boolDocOpened = false;
        DestroyWindow(hWnd_MsgWnd);
    }
}

ATOM startup::registMsgWndCls(HINSTANCE hInstance){
    WNDCLASS wcMsg = {};

    wcMsg.style = 0;
    wcMsg.lpfnWndProc = startup::MsgWndProc;
    wcMsg.hInstance = hInstance;
    wcMsg.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICOMAIN));
    wcMsg.lpszClassName = startup::wcMsgWndCls;

    ATOM atmWcMsg = RegisterClass(&wcMsg);
    if (!atmWcMsg){statechk::errMsgBox(L"10-6", true);}

    return atmWcMsg;
}

HWND startup::createMsgWnd(HINSTANCE hInstance){
    HWND hwndMsgWnd;

    hwndMsgWnd = CreateWindowEx(
        0,                                 // Optional window styles.
        startup::wcMsgWndCls,            // Window class
        NULL, // Window text
        0,               // Window style
        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        HWND_MESSAGE,      // Parent window
        NULL,      // Menu
        hInstance, // Instance handle
        NULL       // Additional application data
    );

    if (hwndMsgWnd == NULL)
        {return NULL;}
    
    hWnd_MsgWnd = hwndMsgWnd;
    return hwndMsgWnd;
}

// true if the function should open the document oneself; wcPath can be NULL
bool startup::ensureSingleInstance(wchar_t *wcPath, HWND hWnd, int nCmdShow){
    static_assert(MAX_PATH > std::char_traits<wchar_t>::length(APP_GUID) + 2); // +2 for safety
    // static_assert(0 > std::char_traits<wchar_t>::length(wcrAppGUID) + 2);
    
    if (!boolCreatedMutex) {CreateMutex(NULL, TRUE, APP_GUID);}
    if ((!boolCreatedMutex) && (GetLastError() == ERROR_ALREADY_EXISTS)){
        static_assert(IS_DEBUG); // need to add mutex for control
        wchar_t wcfilepath[MAX_PATH] = L"error";
        size_t szPathLen = 0; // not checked
        _wgetenv_s(&szPathLen, wcfilepath, MAX_PATH, L"APPDATA"); // number: 1 even for wide. sizeof: 2 for wide
        std::wstring wsPath(wcfilepath);
        wsPath.append(SETTINGS_SINGL_INST_FLD1);
        wsPath.append(SETTINGS_SINGL_INST_FLD2);
        wsPath.append(SETTINGS_SINGL_INST_FLE);
        FILE *fp_mutex = _wfopen(wsPath.c_str(), L"rb");
        if (!fp_mutex){
            return true;
        }
        unsigned long long lluWndCls[2];
        int cat;
        if ((cat = fread(lluWndCls, sizeof(long long), 2, fp_mutex)) != 2){//"%llu %llu", &lluWndClsMain, &lluWndClsCheck)) != 2){
            fclose(fp_mutex);
            return true;
        }
        if (fclose(fp_mutex)){
            statechk::errMsgBox(L"10-1", false);
            return true;
        }
        static_assert(IS_DEBUG); // need to change the cryptic method
        if (lluWndCls[0] != lluWndCls[1]){ // caution it is unsigned
            return true;
        }
        static_assert(sizeof(HWND) == sizeof(unsigned long long));
        // ATOM: unsigned short
        HWND hWndTarget = reinterpret_cast<HWND>(lluWndCls[0]);
        if (!hWndTarget){
            statechk::errMsgBox(L"10-2", false);
            return true;
        }

        unsigned int uintRand = std::rand();
        // for security, send the verification number and compare.
        unsigned int uintExpected = getExpectedVal(uintRand);
        unsigned long long lluFirstCode = ((unsigned long long) uintRand) | (((unsigned long long) nCmdShow) << (8 * sizeof(int)));

        unsigned long long lluRandRes = SendMessage(hWndTarget, WM_CPH_SINGL_INST,
            reinterpret_cast<WPARAM>((LPCWSTR) hWnd), reinterpret_cast<LPARAM>((char*) lluFirstCode));

        static_assert((sizeof(long long) == 8) && (sizeof(int) == 4));
        if (((unsigned int)(lluRandRes & 0xFFFFFFFF)) != uintExpected){
            statechk::errMsgBox(L"10-4", false);
            return true;
        }

        if (!wcPath){
            LRESULT lRes;
            if ((lRes = SendMessage(hWndTarget, WM_CPH_GET_FOCUS, 
                reinterpret_cast<WPARAM>((char*)hWnd), 0))){
                SetForegroundWindow(reinterpret_cast<HWND>(lRes));
                return false;
            }
            return true;
        }

        COPYDATASTRUCT CDS;
        CDS.dwData = DATA_PATH;
        CDS.cbData = (std::wcslen(wcPath) + 1) * sizeof(wchar_t);
        CDS.lpData = wcPath; // the string should not be changed while passing
        if (!(SendMessage(hWndTarget, WM_COPYDATA, reinterpret_cast<WPARAM>(hWnd), 
        reinterpret_cast<LPARAM>(&CDS)))){
            statechk::errMsgBox(L"10-3", false);
            return true;
        }

        unsigned int uintRand2 = lluRandRes >> (8 * sizeof(int));
        static_assert(sizeof(int) * 2 == sizeof(long long));
        unsigned long long lluHashVal2 = getExpectedVal2(uintRand2);
        // NEED_TO_CHECK std::wstring in arg
        lluHashVal2 = lluHashVal2 | (((unsigned long long) getPathHash(std::wstring(wcPath))) << (8 * sizeof(int)));
        if (!SendMessage(hWndTarget, WM_CPH_DOCOPEN, 
            reinterpret_cast<WPARAM>(hWnd), reinterpret_cast<LPARAM>((char*)lluHashVal2))){
            statechk::errMsgBox(L"10-9", false);
            return true;
        }

        return false;
    } else {
        if (!boolCreatedMutex){
            wchar_t wcfilepath[MAX_PATH] = L"error";
            size_t szPathLen = 0; // not checked
            _wgetenv_s(&szPathLen, wcfilepath, MAX_PATH, L"APPDATA"); // number: 1 even for wide. sizeof: 2 for wide
            std::wstring wsPath(wcfilepath);
            wsPath.append(SETTINGS_SINGL_INST_FLD1);
            CreateDirectoryW(wsPath.c_str(), NULL);
            wsPath.append(SETTINGS_SINGL_INST_FLD2);
            CreateDirectoryW(wsPath.c_str(), NULL);
            wsPath.append(SETTINGS_SINGL_INST_FLE);
            FILE *fp_mutex = _wfopen(wsPath.c_str(), L"wb");
            if (!fp_mutex){
                statechk::errMsgBox(L"10-8", false);

                boolCreatedMutex = true; 
                static_assert(IS_DEBUG);
            } else {
                HWND hWndArr[2] = {hWnd, hWnd};
                fwrite(hWndArr, sizeof(HWND), 2, fp_mutex);
                fflush(fp_mutex);
                fclose(fp_mutex);
            }
            boolCreatedMutex = true;
        }

        return true;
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

// 1: sender sends the rand and nCmdShow, recv responds with calculated code and new rand
// 2: sender sends the path
// 3: sender sends the calculated code and the path hash

static LRESULT recvPath(HWND hWnd_sender, std::wstring path){
    // to use the data after SendMessage returns, it must copy the data
    // data must be treated read-only
    if (!umHWndPre.count(hWnd_sender)){return FALSE;}
    if (!(umHWndPre[hWnd_sender].wstr.empty())){
        umHWndPre.erase(hWnd_sender);
        return FALSE;
    }
    umHWndPre[hWnd_sender].wstr = path;
    return TRUE;
}

static LRESULT recvHWnd(HWND hWnd_sender, unsigned int uintRand, int nCmdShow){
    while (true){
        if ((!quHWndTimeOut.empty()) && umHWndPre.count(quHWndTimeOut.front().hWnd)){
            quHWndTimeOut.pop();
        } else if ((umHWndPre.size() > ALLOWED_HWNDS) && 
        (difftime(std::time(0), quHWndTimeOut.front().time) > ALLOWED_TIME_INTERVAL)){
            umHWndPre.erase(quHWndTimeOut.front().hWnd);
            quHWndTimeOut.pop();
        } else {
            break;
        }
    }
    if (umHWndPre.count(hWnd_sender)){
        umHWndPre.erase(hWnd_sender);
        return 0;
    } // the sender will know at copydata anyway
    struct hWndTimeOut timeout = {};
    timeout.hWnd = hWnd_sender;
    timeout.time = std::time(0);
    quHWndTimeOut.push(timeout);
    unsigned int uintRand2 = static_cast<unsigned int>(std::rand());
    struct hWndEntry entTmp = {};
    entTmp.nCmdShow = nCmdShow;
    entTmp.rand = uintRand2;
    entTmp.wstr = L"";
    umHWndPre.insert({hWnd_sender, entTmp}); // WHAT_TO_LEARN: entTmp shouldn't be in the {}. i.e. {,{,,}}
    return reinterpret_cast<LRESULT>((char*) ((((unsigned long long) uintRand2) << (8 * sizeof(int))) | ((unsigned long long) getExpectedVal(uintRand))));
}

static LRESULT docOpenRequest(HWND hWnd_sender, unsigned int pathHash, unsigned int randRet, HWND hWnd_msg){
    if (!umHWndPre.count(hWnd_sender)) {return FALSE;}
    if (umHWndPre[hWnd_sender].wstr.empty()) {
        umHWndPre.erase(hWnd_sender);
        return FALSE;
    }
    unsigned long exp = 0;
    if (randRet != (exp = getExpectedVal2(umHWndPre[hWnd_sender].rand))){
        umHWndPre.erase(hWnd_sender);
        return FALSE;
    }
    if (pathHash != getPathHash(umHWndPre[hWnd_sender].wstr)){
        umHWndPre.erase(hWnd_sender);
        return FALSE;
    }

    std::wstring wsPath = umHWndPre[hWnd_sender].wstr;
    int nCmdShow = umHWndPre[hWnd_sender].nCmdShow;
    umHWndPre.erase(hWnd_sender);
    if (!timerID){
        if (!(timerID = SetTimer(hWnd_msg, 1, USER_TIMER_MINIMUM, NULL))){
            statechk::errMsgBox(L"10-5", false);
            return FALSE;
        }
    }
    struct openlist lTmp = {};
    lTmp.nCmdShow = nCmdShow;
    lTmp.path = wsPath;
    quFilesToOpen.push(lTmp);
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

// returns 0 if the item does not exist, 1 in other cases
int startup::wndClosed(HWND hWnd){
    if (!umOpenDocs.count(hWnd)){
        return 0;
    }
    delete umOpenDocs[hWnd];
    umOpenDocs.erase(hWnd);

    if (umOpenDocs.empty()){
        DestroyWindow(hWnd_MsgWnd);
    }

    return 1;
}

// returns hWnd on success, 0 on failure
static HWND setupDocument(mainwin *wndNew, const wchar_t *wcWndCls, int nCmdShow){
    HWND hWnd_new = wndNew->createWnd(wcWndCls);
    if (!hWnd_new) {
        return hWnd_new; // the caller deletes the mainwin
    }
    umOpenDocs.insert({hWnd_new, wndNew});
    wndNew->setupWnd(nCmdShow);
    return hWnd_new;
}

// returns hWnd on success, 0 on failure
HWND startup::newDocument(std::wstring wsPath, HINSTANCE hInstance, const wchar_t *wcWndCls, int nCmdShow){
    mainwin *wndNew = new mainwin(hInstance, wsPath);
    HWND ret = setupDocument(wndNew, wcWndCls, nCmdShow);
    if (!ret){
        delete wndNew; // caution!!
    }
    return ret;
}

// returns hWnd on success, 0 on failure
HWND startup::newDocument(HINSTANCE hInstance, const wchar_t *wcWndCls, int nCmdShow){
    mainwin *wndNew = new mainwin(hInstance);
    HWND ret = setupDocument(wndNew, wcWndCls, nCmdShow);
    if (!ret){
        delete wndNew; // caution!!
    }
    return ret;
}

void startup::readSettings(){
    wchar_t wcfilepath[MAX_PATH] = L"error";
    size_t szRead = 0;
    _wgetenv_s(&szRead, wcfilepath, MAX_PATH, L"APPDATA");
    std::wstring wsPath(L"\\\\?\\");
    wsPath.append(wcfilepath);
    wsPath.append(SETTINGS_SINGL_INST_FLD1);
    wsPath.append(SETTINGS_SINGL_INST_FLD2);
    wsPath.append(SETTINGS_GENERAL_FLE);

    HANDLE hSettings = CreateFileW(wsPath.c_str(), GENERIC_READ, 
    FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL); // write blocked to prevent corruption
    if (hSettings == INVALID_HANDLE_VALUE){
        DWORD dwErr = GetLastError();
        if ( dwErr != ERROR_FILE_NOT_FOUND){
            statechk::errMsgBox(L"10-10", false, true, dwErr);
        }
    } else {
        unsigned long long lluID = 0;
        DWORD dwBytesRead = 0;
        if (!ReadFile(hSettings, &lluID, sizeof(unsigned long long), &dwBytesRead, NULL)){
            statechk::errMsgBox(L"10-11", false, true);
        } else if (dwBytesRead < sizeof(unsigned long long)){
            statechk::errMsgBox(L"10-13-1", false);
        } else if (lluID != APP_SETTINGSFILE_ID){
            static_assert(2^64 > APP_SETTINGSFILE_ID);
            statechk::errMsgBox(L"10-14", false);
        } else {
            int intNameBytes = 20;
            while (true){
                char cItmName[intNameBytes + 1];
                cItmName[intNameBytes] = '\0';
                static_assert(sizeof(char) == 1);
                if (!ReadFile(hSettings, cItmName, intNameBytes, &dwBytesRead, NULL)){
                    statechk::errMsgBox(L"10-13-2", false);
                    break;
                }
                if (!dwBytesRead){
                    // it is possible that this is the end of the file
                    break;
                }
                if (dwBytesRead < intNameBytes){
                    statechk::errMsgBox(L"10-12-1", false);
                    break;
                }

                unsigned long long lluRet = settings::readValues(hSettings, cItmName);
                if(lluRet & 0xFFFFFFFF){
                    statechk::errMsgBox(L"10-12-2", false, true, (DWORD) (lluRet & 0xFFFFFFFF));
                    break;
                } else if (lluRet){
                    statechk::errMsgBox(L"10-12-3", false);
                    break;
                }
            }
        }
        if (!CloseHandle(hSettings)){
            statechk::errMsgBox(L"10-12-4", false, true);
        }
    }
}

void startup::saveSettings(){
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
            statechk::errMsgBox(L"10-15-8", false, true, dwErr);
        }
    } else {
        unsigned long long lluID = APP_SETTINGSFILE_ID;
        DWORD dwBytesRead = 0;
        if (!WriteFile(hSettings, &lluID, sizeof(unsigned long long), &dwBytesRead, NULL)){
            statechk::errMsgBox(L"10-15-1", false, true);
        } else if (dwBytesRead < sizeof(unsigned long long)){
            statechk::errMsgBox(L"10-15-2", false);
        } else {
            int intSetCnt = settings::getSettingCnt();
            int intNameBytes = 20;
            for (int i = 0; i < intSetCnt; i++){
                char cItmName[intNameBytes + 1] = {0};
                strncpy(cItmName, settings::arrSetting[i], intNameBytes);
                static_assert(sizeof(char) == 1);
                if (!WriteFile(hSettings, cItmName, intNameBytes, &dwBytesRead, NULL)){
                    statechk::errMsgBox(L"10-15-3", false);
                    continue;
                }
                if (dwBytesRead < intNameBytes){
                    statechk::errMsgBox(L"10-15-4", false);
                    continue;
                }

                unsigned long long lluRet = settings::writeValues(hSettings, cItmName);
                if(lluRet & 0xFFFFFFFF){
                    statechk::errMsgBox(L"10-15-5", false, true, (DWORD) (lluRet & 0xFFFFFFFF));
                } else if (lluRet){
                    statechk::errMsgBox(L"10-15-6", false);
                }
            }
        }
        if (!CloseHandle(hSettings)){
            statechk::errMsgBox(L"10-15-7", false, true);
        }
    }
}

LRESULT CALLBACK startup::MsgWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    if (uMsg == WM_CPH_SINGL_INST){
        HWND hwndRecv = reinterpret_cast<HWND>((char*)wParam);
        unsigned long long lluLPar = reinterpret_cast<unsigned long long>((char*) lParam);
        unsigned int uintRand = lluLPar & 0xFFFFFFFF;
        int nCmdShow = lluLPar >> (8 * sizeof(int));
        return recvHWnd(hwndRecv, uintRand, nCmdShow);
    }
    else if (uMsg ==  WM_CPH_DOCOPEN){
        unsigned long long ret = reinterpret_cast<unsigned long long>((char*) lParam);
        unsigned int pathHash = (unsigned int) (ret >> (8 * sizeof(int)));
        HWND hWndRecv = reinterpret_cast<HWND>((char*)wParam);
        return docOpenRequest(hWndRecv, pathHash, (unsigned int) (ret & 0xFFFFFFFF), hWnd);
    }
    else if (uMsg == WM_CPH_GET_FOCUS) {
        HWND hWndRecv = reinterpret_cast<HWND>((char*) wParam);
        if (umHWndPre.count(hWndRecv)){
            umHWndPre.erase(hWndRecv);
            return reinterpret_cast<LRESULT>(umOpenDocs.begin()->first);
        } else {
            return FALSE;
        }
    } else {
        switch (uMsg){
            case WM_DESTROY:
            {
                if (boolDocOpened){
                    startup::saveSettings();
                }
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

            case WM_TIMER:
            {
                while (!quFilesToOpen.empty()){
                    const wchar_t *wcPath = quFilesToOpen.front().path.c_str();
                    int nCmdShow = quFilesToOpen.front().nCmdShow;
                    startup::newDocument(wcPath, startup_hInstance, startup::wcMainWndCls, nCmdShow);
                    quFilesToOpen.pop();
                }
                KillTimer(hWnd, timerID);
                timerID = 0;
                return 0;
            }

            default:
            {
                return DefWindowProc(hWnd, uMsg, wParam, lParam);
            }
        }
    }
}