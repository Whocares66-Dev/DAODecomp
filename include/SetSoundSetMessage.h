#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    wstring(const wchar_t*);
    ~wstring();
    void operator=(const wstring&);
};
}
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message&);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
class SetSoundSetMessage : public Messages::GameMessage {
public:
    std::wstring name;
    int unk18[6];
    SetSoundSetMessage();
    SetSoundSetMessage(const SetSoundSetMessage& other);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~SetSoundSetMessage();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    static void* Create();
    struct GetType { static unsigned int s_guard; };
};
