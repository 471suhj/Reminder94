#include "StateCheck.h"

wchar_t statechk::wcAppName[] = L"ComphyCat Reminder";

const wchar_t* arrTxt[TXT_MAX_CNT] = {};

void startup::setTxt(){
    // winmain, startup, statecheck
    arrTxt[TXT_1_DPIAWARE] = L"Process가 DPIAware로 설정되지 못함.";
    arrTxt[TXT_1_ERROR1] = L"오류가 발생했습니다. (";
    arrTxt[TXT_1_ERROR2] = L")";
    arrTxt[TXT_1_ERROR3] = L" 프로그램을 종료합니다.";
    arrTxt[TXT_1_ERROR4] = L"\n추가 정보: ";
}