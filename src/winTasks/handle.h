#ifndef WIN_TASKS__HANDLE_H
#define WIN_TASKS__HANDLE_H

#include <windows.h>

class HDCHandle {

public:
    HDCHandle() = delete;
    HDCHandle(const HDCHandle&) = delete;
    HDCHandle& operator=(const HDCHandle&) = delete;

    HDCHandle(HWND hWnd_);
    ~HDCHandle();

    void tryRelease();
    HDC value() const;

private:

    bool isReleased = false;
    HWND hWnd = nullptr;
    HDC hDC = nullptr;
};

#endif