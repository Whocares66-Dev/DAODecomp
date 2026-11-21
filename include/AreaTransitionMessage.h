#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    char pad[0x1c];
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
    virtual void* vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*);
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    __forceinline void* GetType() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
}
class AreaTransitionMessage : public Messages::GameMessage {
public:
    AreaTransitionMessage();
    AreaTransitionMessage(const AreaTransitionMessage&);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~AreaTransitionMessage();
    virtual void Read_UInt(void*);
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    static void* Create();
    std::wstring fromAreaTag;
    int toPinIndex;
};
