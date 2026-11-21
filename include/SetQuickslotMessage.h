#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    wstring(const wchar_t*);
    ~wstring();
    int pad[7];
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
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void*);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static ClassInfo s_classInfo;
};
class __declspec(novtable) GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
class SetQuickslotMessage : public Messages::GameMessage {
public:
    SetQuickslotMessage();
    SetQuickslotMessage(const SetQuickslotMessage&);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~SetQuickslotMessage();
    virtual void Read(void*);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int unk4;
    int unk8;
    int unkC;
    std::wstring text10;
    std::wstring text2C;
};





