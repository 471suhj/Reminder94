#include "core/session.h"

#include <string>
#include <string_view>
#include "core/sessionManager.h"
#include "uiText.h"

using namespace std;

void Session::onObjectDeletion(WndMainWindow* inst){
    sessionManager::callbacks::onSessionInstDelete(inst);
}

void Session::onActivate(WndMainWindow* inst){
    sessionManager::callbacks::onWindowActivate(inst);
}

void Session::onInstFilePathChanged() {

}

void Session::onInstFileNameChanged() {
    wstring appTitle = this->propertyFileName;
    if (appTitle.length() > 0) {
        appTitle.append(uiText::getText(UiText::SessionAppTitleSplitter)).append(uiText::getText(UiText::AppName));
    } else {
        appTitle = uiText::getText(UiText::AppName);
    }

    this->window->setWindowText(appTitle);
}
