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

template<typename T>
class LocalFreeHandle {
public:
    LocalFreeHandle() {}
    LocalFreeHandle(const LocalFreeHandle&) = delete;
    LocalFreeHandle& operator=(const LocalFreeHandle&) = delete;

    ~LocalFreeHandle() {
        if (this->pointer) {
            LocalFree(reinterpret_cast<HLOCAL>(reinterpret_cast<void*>(this->pointer)));
        }
    }

    T* ptr(){
        return &(this->pointer);
    }

    T value(){
        return this->pointer;
    }

private:

    T pointer = nullptr;

};

#endif