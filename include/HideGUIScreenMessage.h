#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    virtual void* GetType();
    virtual ~GameMessage();
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
class HideGUIScreenMessage : public Messages::GameMessage {
public:
    HideGUIScreenMessage();
    HideGUIScreenMessage(const std::wstring& screenName);
    HideGUIScreenMessage(const HideGUIScreenMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~HideGUIScreenMessage();
    virtual void Read_UInt(void* stream);
    virtual void vf14();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    static void* Create();
    std::wstring screenNameStr;
};
