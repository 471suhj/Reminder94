#include "uiText.h"

#include <cstddef>

using namespace std;

namespace uiText {

namespace {

constexpr size_t v(UiText val) {
    return static_cast<size_t>(val);
}

constexpr const wchar_t* uiTextValues[] = {
    [v(UiText::StateChkErrMsg1)] = L"오류가 발생했습니다. (",
    [v(UiText::StateChkErrMsg2)] = L")",
    [v(UiText::StateChkErrMsg3)] = L" 프로그램을 종료합니다.",
    [v(UiText::StateChkErrMsg4)] = L"\n추가 정보: ",
};

static_assert(sizeof(uiTextValues)/sizeof(wchar_t*) == v(UiText::Count));

} // namespace

const wchar_t* getText(UiText val){
    return uiTextValues[v(val)];
}

} // namespace uiText