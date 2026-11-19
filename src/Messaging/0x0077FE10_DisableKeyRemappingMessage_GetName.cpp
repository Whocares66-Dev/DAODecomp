namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class DisableKeyRemappingMessage : public Messages::GameMessage {
public:
    DisableKeyRemappingMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
    static Messages::Message* Create();
};

// FUNCTION: 0x0077FE10
void* DisableKeyRemappingMessage::GetName()
{
    static std::wstring s_name(L"DisableKeyRemappingMessage");
    return &s_name;
}
