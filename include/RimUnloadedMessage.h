#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    wstring(const wchar_t*);
    ~wstring();
    char storage[28];
};
}
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message&);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~Message();
    virtual void Read_UInt(void*);
    virtual void Read(void*);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    struct GetType { static unsigned int s_guard; };
    virtual void Read(void*);
    static ClassInfo s_classInfo;
};
}
class RimUnloadedMessage : public Messages::GameMessage {
public:
    static void* Create();
    RimUnloadedMessage();
    RimUnloadedMessage(const RimUnloadedMessage&);
    RimUnloadedMessage(const std::wstring&);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~RimUnloadedMessage();
    virtual void Read_UInt(void*);
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    std::wstring name;
};



