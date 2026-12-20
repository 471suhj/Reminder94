#ifndef SETTINGS_H
#define SETTINGS_H

#include <windows.h>
#include <string>

#define SETTINGS_SINGL_INST_FLD1 L"\\Comphy\\"
#define SETTINGS_SINGL_INST_FLD2 L"Rem94\\"
#define SETTINGS_SINGL_INST_FLE L"file00000"
#define SETTINGS_GENERAL_FLE L"file00001"

namespace settings {
    unsigned long long readValues(HANDLE handle, char *name);
    unsigned long long writeValues(HANDLE handle, char *name);
    int getSettingCnt();

    extern const char *arrSetting[];

    extern bool winPosUseDefault;
    extern bool winPosUsed;
    extern int winPosX;
    extern int winPosY;
    extern int winWidth;
    extern int winHeight;
    extern int winMaxim;

    extern std::wstring dirSave;

    namespace mainWindow{
        void updateSize(int width, int height);
        void updateLocation(int x, int y);
        void updateWindowState(bool isMaximized);
        bool getUseDefaultPosition();
        bool getIfMaximized();
        void getSizeAndLocation(int* x, int* y, int* width, int* height);
        void applyCascadeWhenNeeded(int offset);
    } // namespace mainWindow

    void readSettings();
    void saveSettings();
} // namespace settings

#endif