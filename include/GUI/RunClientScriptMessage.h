#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}
namespace Messages {
struct ClassInfo { int id; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual ClassInfo* GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual void unk3();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class GUIMessage : public Messages::Message {
public:
    __forceinline Messages::ClassInfo* GetType() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
    struct GetType { static unsigned int s_guard; };
    virtual ~GUIMessage();
    static Messages::ClassInfo s_classInfo;
};
class RunClientScriptMessage : public GUIMessage {
public:
    RunClientScriptMessage();
    RunClientScriptMessage(const RunClientScriptMessage& other);
    virtual Messages::ClassInfo* GetType();
    struct GetType { static unsigned int s_guard; };
    virtual RunClientScriptMessage* Clone();
    virtual void InitType();
    virtual ~RunClientScriptMessage();
    virtual void Read_UInt(void* stream);
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    std::wstring name;
    char pad[24];
};
}
