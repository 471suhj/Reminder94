#ifndef STARTUP_H
#define STARTUP_H
#include <windows.h>
#include "mainwin.h"

#define ALLOWED_HWNDS 50 // allowed # of unresponded hwnd hashes
// kept short as it doesnt matter unless the # of unresponded file exceeds ALLOWED_HWNDS
#define ALLOWED_TIME_INTERVAL 30 // allowed time in seconds until unresponded hwnd hashes are deleted
#define DATA_PATH 51 // ensures that COPYDATA contains file path in the data part

#define SETTINGS_SINGL_INST_FLD L"\\Comphy\\Rem94\\"
#define SETTINGS_SINGL_INST_FLD1 L"\\Comphy\\"
#define SETTINGS_SINGL_INST_FLD2 L"Rem94\\"
#define SETTINGS_SINGL_INST_FLE L"file00000"
#define SETTINGS_SINGL_INST_LEN ((sizeof(SETTINGS_SINGL_INST_FLD) + sizeof(SETTINGS_SINGL_INST_FLD)) / 2 + 10)


namespace startup {

    extern const wchar_t *wcMainWndCls;

    void setHInstance(HINSTANCE); // for inevitable cases only
    mainwin *getMainWin(HWND hWnd);
    void checkIfNoneOpen();

    ATOM registMsgWndCls(HINSTANCE hInstance, const wchar_t *wcClsName);
    HWND createMsgWnd(const wchar_t* wcWndClass, HINSTANCE hInstance);
    bool ensureSingleInstance(wchar_t *wcPath, HWND hWnd, int nCmdShow);

    int wndClosed(HWND hWnd);

    HWND newDocument(std::wstring wsPath, HINSTANCE hInstance, const wchar_t *wcWndCls, int nCmdShow);
    HWND newDocument(HINSTANCE hInstance, const wchar_t *wcWndCls, int nCmdShow);

    LRESULT CALLBACK MsgWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

}

    extern UINT WM_CPH_SINGL_INST;
    extern UINT WM_CPH_DOCOPEN;
    extern UINT WM_CPH_GET_FOCUS;

#endif