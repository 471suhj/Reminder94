#ifndef UI_TEXT_H
#define UI_TEXT_H

#include <cstddef>
#include <string_view>

enum class UiText: std::size_t {
    AppName,

    // notif
    StateChkErrMsg1,
    StateChkErrMsg2,
    StateChkErrMsg3,
    StateChkErrMsg4,

    // sessionManager/Session
    SessionAppTitleSplitter,
    SessionTemporaryDocumentName,

    Count
};

namespace uiText {
    std::wstring_view getText(UiText val);
    inline const wchar_t* getTextPtr(UiText val) {return getText(val).data();}
}

#endif