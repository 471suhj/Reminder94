#include "winTasks/handle.h"

#include <windows.h>

using namespace std;

HDCHandle::HDCHandle(HWND hWnd_): hWnd{hWnd_} {
    hDC = GetDC(hWnd);
}

HDCHandle::~HDCHandle() {
    tryRelease();
}

void HDCHandle::tryRelease() {
    if (!isReleased && hDC) {
        ReleaseDC(hWnd, hDC);
    }
    
    isReleased = true;
}

HDC HDCHandle::value() const {
    return hDC;
}