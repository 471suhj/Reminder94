#ifndef CORE__SESSION_H
#define CORE__SESSION_H

#include <string>
#include <string_view>
#include "windowClasses/wndMain.h"

#define SPROPERTY(type, name, callback) \
public: \
    const type& get##name() { \
        return property##name; \
    } \
 \
    void set##name(const type& val) { \
        property##name = val; \
        callback(); \
    } \
private: \
    type property##name{};

class Session {

SPROPERTY(std::wstring, FilePath, onInstFilePathChanged)
SPROPERTY(std::wstring, FileName, onInstFileNameChanged)
#undef SPROPERTY

private:

    static void onObjectDeletion(WndMain* inst);
    static void onActivate(WndMain* inst);

public:

    Session() = delete;
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;
    Session(std::wstring_view tempFileName, int nCmdShow);
    Session(std::wstring_view filePath, std::wstring_view fileName, int nCmdShow);
    ~Session();

    bool initialize();
    WndMain* getWindow() const;

private:

    WndMain* window = nullptr;
    int nCmdShow = 0;
    
    void construct();
    void onInstFilePathChanged();
    void onInstFileNameChanged();

};

#endif