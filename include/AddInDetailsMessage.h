#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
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
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
}
class AddInDetailsMessage : public Messages::Message {
public:
    AddInDetailsMessage();
    AddInDetailsMessage(const AddInDetailsMessage& other);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();

    std::wstring name;
    int unk1C;
    static Messages::ClassInfo s_classInfo;
    static void * Create();
    struct GetType { static unsigned int s_guard; };
};


