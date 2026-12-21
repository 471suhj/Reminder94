#ifndef CORE__SINGLE_INSTANCE_H
#define CORE__SINGLE_INSTANCE_H

#include <windows.h>

namespace singleInstance {

HWND getOtherWindow(bool *isSuccess);

} // namespace singleInstance

#endif