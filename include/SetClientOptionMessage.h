#pragma once

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Serialize(void* p);
};

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    int unk[7];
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
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
class __declspec(novtable) GameMessage : public Message {
public:
    struct GetType { static unsigned int s_guard; };
    static ClassInfo s_classInfo;
};
}
class SetClientOptionMessage : public Messages::GameMessage {
public:
    SetClientOptionMessage();
    SetClientOptionMessage(const SetClientOptionMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~SetClientOptionMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    static void* Create();
    std::wstring name;
    std::wstring value;
};


