#pragma once
#include <windows.h>
namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}
namespace Messages {
struct ClassInfo { int id; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* ar);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class GUIMessage : public Messages::Message {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
class PrintToLogMessage : public GUIMessage {
public:
    PrintToLogMessage(const std::wstring& text, short level);
    PrintToLogMessage(const PrintToLogMessage& other);
    virtual void* GetType();
    virtual PrintToLogMessage* Clone();
    virtual void InitType();
    virtual ~PrintToLogMessage();
    virtual void Read(void* ar);
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring PrintToLogMessage_data;
    short level;
};
}

