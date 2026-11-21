#pragma once
namespace std {
class wstring {
    char data[28];
public:
    wstring();
    wstring(const wstring&);
    wstring(const wchar_t*);
    ~wstring();
};
}
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message&);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*);
};
class GameMessage : public Message {
public:
    struct GetType { static unsigned int s_guard; };
    static ClassInfo s_classInfo;
};
}
class SetFullScreenGUIMessage : public Messages::GameMessage {
public:
    SetFullScreenGUIMessage();
    SetFullScreenGUIMessage(const std::wstring&);
    SetFullScreenGUIMessage(const SetFullScreenGUIMessage&);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~SetFullScreenGUIMessage();
    virtual void Read_UInt(void*);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    static void* Create();
    std::wstring name;
};
