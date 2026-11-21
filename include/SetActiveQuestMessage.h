#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    int unk0[7];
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
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
class SetActiveQuestMessage : public Messages::GameMessage {
public:
    SetActiveQuestMessage();
    SetActiveQuestMessage(const SetActiveQuestMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~SetActiveQuestMessage();
    virtual void Read(void*);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    static void* Create();
    std::wstring name;
};

