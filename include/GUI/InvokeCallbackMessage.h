#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    int buf[5];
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
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* ar);
    static ClassInfo s_classInfo;
};
class __declspec(novtable) GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
namespace GUI {
class InvokeCallbackMessage : public Messages::GameMessage {
public:
    InvokeCallbackMessage();
    InvokeCallbackMessage(const InvokeCallbackMessage& other);
    InvokeCallbackMessage(std::wstring* movie, std::wstring* function, std::wstring* argument);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~InvokeCallbackMessage();
    virtual void Read(void* ar);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring name4;
    int pad18[2];
    std::wstring name20;
    int pad34[2];
    std::wstring name3C;
    int pad50[2];
};
}





