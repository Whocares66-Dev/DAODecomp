namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetBehaviourMessage : public Messages::Message {
public:
    SetBehaviourMessage(const SetBehaviourMessage& other) : Messages::Message(other) {
        field4 = other.field4;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    int field4;
};

// FUNCTION: 0x007ACA70
void* SetBehaviourMessage::GetName()
{
    static std::wstring s_name(L"SetBehaviourMessage");
    return &s_name;
}
