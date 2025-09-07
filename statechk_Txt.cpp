#include "StateCheck.h"

wchar_t statechk::wcAppName[] = L"ComphyCat Reminder";

wchar_t* arrTxt[] = {
    // winmain, startup, statecheck
    [TXT_1_DPIAWARE] = L"Process가 DPIAware로 설정되지 못함.",
    [TXT_1_ERROR1] = L"오류가 발생했습니다. (",
    [TXT_1_ERROR2] = L")",
    [TXT_1_ERROR3] = L" 프로그램을 종료합니다.",
    [TXT_1_ERROR4] = L"\n추가 정보: ",
};