#include "core/session.h"

#include <string_view>
#include <new>
#include "windowClasses/mainWindow.h"

using namespace std;

Session::Session(wstring_view tempFileName, int nCmdShow_): propertyFileName{tempFileName}, nCmdShow{nCmdShow_} {
    construct();
}

Session::Session(wstring_view filePath, wstring_view fileName, int nCmdShow_): propertyFilePath(filePath), propertyFileName(fileName), nCmdShow{nCmdShow_} {
    construct();
}

Session::~Session() {
    if (!this->window->forceDelete()) {
        this->window->forceCloseWindow();
    }
}

bool Session::initialize() {
    if (!this->window) {
        return false;
    }

    if (!(this->window->initialize(nCmdShow))) {
        return false;
    }

    this->onInstFileNameChanged();

    return true;
}

WndMainWindow* Session::getWindow() const {
    return this->window;
}

void Session::construct() {
    this->window = new (nothrow) WndMainWindow(WndMainCallbacks{.onObjectDeletion = onObjectDeletion, .onActivate = onActivate});
}