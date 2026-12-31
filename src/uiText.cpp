#include "uiText.h"

#include <cstddef>
#include <string_view>

using namespace std;

namespace uiText {

namespace {

constexpr size_t v(UiText val) {
    return static_cast<size_t>(val);
}

constexpr wstring_view uiTextValues[] = {
    [v(UiText::AppName)] = L"컴피캣 리마인더",
    [v(UiText::StateChkErrMsg1)] = L"오류가 발생했습니다. (",
    [v(UiText::StateChkErrMsg2)] = L")",
    [v(UiText::StateChkErrMsg3)] = L" 프로그램을 종료합니다.",
    [v(UiText::StateChkErrMsg4)] = L"\n추가 정보: ",
    [v(UiText::SessionAppTitleSplitter)] = L" - ",
    [v(UiText::SessionTemporaryDocumentName)] = L"문서",
};

static_assert(sizeof(uiTextValues)/sizeof(wstring_view) == v(UiText::Count));

} // namespace

wstring_view getText(UiText val){
    return uiTextValues[v(val)];
}

} // namespace uiText