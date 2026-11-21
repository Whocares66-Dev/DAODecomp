#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    int pad[4];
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
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class GoToCodexMessage : public Messages::Message {
public:
    GoToCodexMessage();
    GoToCodexMessage(const GoToCodexMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage();
    virtual void Read_UInt(void* ar);
    virtual void* GetName();
    void Read(void* ar);
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring text;
    int unk14[3];
};
}
