#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    wchar_t* buf;
    unsigned int len, res;
};
}
namespace Messages {
struct ClassInfo { int id; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message&);
    virtual ClassInfo* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*);
    static int s_instanceCount;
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
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
class RunScriptMessage : public GUIMessage {
public:
    RunScriptMessage();
    RunScriptMessage(const RunScriptMessage& other);
    virtual Messages::ClassInfo* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~RunScriptMessage();
    virtual void Read_UInt(void*);
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring scriptText;
    int unk10[4];
};
}
