#pragma once

namespace std {
struct wstring {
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
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    __forceinline void* GetType();
    static ClassInfo s_classInfo;
};
}
class PushGUIScreenMessage : public Messages::GameMessage {
public:
    PushGUIScreenMessage();
    PushGUIScreenMessage(const std::wstring&);
    PushGUIScreenMessage(const PushGUIScreenMessage&);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~PushGUIScreenMessage();
    virtual void Read(void*);
    virtual void* GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    static void* Create();
    struct GetType { static unsigned int s_guard; };
    std::wstring name;
};
