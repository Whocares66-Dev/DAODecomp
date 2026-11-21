#pragma once
namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int data[7];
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
class PrintToLogWindowMessage : public GUIMessage {
public:
    PrintToLogWindowMessage(const std::wstring& text, const std::wstring& logType, bool flag);
    PrintToLogWindowMessage(const PrintToLogWindowMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~PrintToLogWindowMessage();
    virtual void Read(void* archive);
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    static void* CreateDefault();
    std::wstring text4;
    std::wstring text20;
    bool unk3C;
};
}


