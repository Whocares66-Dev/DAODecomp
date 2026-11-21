#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    int buf[4];
    unsigned int size;
    unsigned int capacity;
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
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
}
class ShowItemExamineMessage : public Messages::Message {
public:
    ShowItemExamineMessage();
    ShowItemExamineMessage(const ShowItemExamineMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~ShowItemExamineMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring name;
    int unk1C;
    bool flag20;
    bool flag21;
};
