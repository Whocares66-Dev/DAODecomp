#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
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
class __declspec(novtable) GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
class DisplayFloatyMessage : public Messages::GameMessage {
public:
    DisplayFloatyMessage();
    DisplayFloatyMessage(const DisplayFloatyMessage& other);
    DisplayFloatyMessage(int object, const std::wstring& t, int style, int colour, float duration);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~DisplayFloatyMessage();
    virtual void Read(void* stream);
    static void* Create();
    int unk4;
    std::wstring text;
    int unk24;
    unsigned int colour;
    float duration;
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};


