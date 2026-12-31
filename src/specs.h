#ifndef SPECS_H
#define SPECS_H

// ERROR: available from CODE13

constexpr wchar_t APP_NAME[] = L"ComphyCat Reminder";

#define APP_GUID_STRING L"57d12136-bdae-4ce5-b985-e26b69d88daa"
constexpr wchar_t APP_GUID[] = APP_GUID_STRING; // type check needed
constexpr wchar_t MSG_WINDOW_CLASS_NAME[] = L"MessageWndClass-" APP_GUID_STRING;
static_assert(sizeof(MSG_WINDOW_CLASS_NAME)/sizeof(wchar_t) <= 256);
#undef APP_GUID_STRING

constexpr unsigned long long APP_SETTINGSFILE_ID = 7328611144207304737ULL;

constexpr int CASCADE_OFFSET = 25;

constexpr int SINGLE_INSTANCE_WINDOW_WAIT_TIMES = 5;
constexpr int SINGLE_INSTANCE_WINDOW_WAIT_MSECONDS = 1000;
constexpr int SINGLE_INSTANCE_REQUEST_ORIGIN_COUNT = 7;
constexpr int SINGLE_INSTANCE_REQUEST_TIMEOUT_SECONDS = 20;

#endif