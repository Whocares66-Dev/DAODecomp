#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& source);
    wstring(const wchar_t* s);
    ~wstring();
    int pad[6];
};
}
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class GoToQuestMessage : public Messages::Message {
public:
    GoToQuestMessage();
    GoToQuestMessage(const GoToQuestMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToQuestMessage() {}
    virtual void Read(void* ar);
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    typedef struct GetType GetTypeGuard;
    std::wstring text;
    int pad2[1];
    unsigned char flag;
};
}

