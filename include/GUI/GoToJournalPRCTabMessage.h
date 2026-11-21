#pragma once
namespace std {
struct wstring {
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
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class GoToJournalPRCTabMessage : public Messages::Message {
public:
    GoToJournalPRCTabMessage();
    GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage&);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
virtual void Read_UInt(void*);
    std::wstring name;
    int unkPad[6];
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}


