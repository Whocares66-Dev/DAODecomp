#pragma once
namespace std {
struct wstring {
    int raw[5];
    wstring();
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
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
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    struct GetType { static unsigned int s_guard; };
    static ClassInfo s_classInfo;
};
}
class ToggleFullScreenGUIMessage : public Messages::GameMessage {
public:
    ToggleFullScreenGUIMessage();
    ToggleFullScreenGUIMessage(const ToggleFullScreenGUIMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~ToggleFullScreenGUIMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    static void* Create();
    std::wstring name;
    int unk18[2];
};

