#ifndef UI_TEXT_H
#define UI_TEXT_H

#include <cstddef>

enum class UiText: std::size_t {
    StateChkErrMsg1,
    StateChkErrMsg2,
    StateChkErrMsg3,
    StateChkErrMsg4,

    Count
};

namespace uiText {
    const wchar_t* getText(UiText val);
}

#endif