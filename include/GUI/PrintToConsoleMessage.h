#pragma once
#include <windows.h>
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int unk0, unk4, unk8, unkC, unk10;
};
}
namespace Messages {
struct ClassInfo { int id; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class GUIMessage : public Messages::Message {
public:
    GUIMessage() {}
    GUIMessage(const GUIMessage& other) : Messages::Message(other) {}
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
class PrintToConsoleMessage : public GUIMessage {
public:
    PrintToConsoleMessage(const std::wstring& text, int kind, float seconds);
    PrintToConsoleMessage(const PrintToConsoleMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~PrintToConsoleMessage();
    virtual void Read(void* ar);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring text;
    int unk18;
    int unk1C;
    int kind;
    float seconds;
};
}
