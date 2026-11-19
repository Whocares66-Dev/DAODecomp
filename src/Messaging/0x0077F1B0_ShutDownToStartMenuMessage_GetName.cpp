namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
};
}

class ShutDownToStartMenuMessage : public Messages::Message {
public:
    ShutDownToStartMenuMessage() {}
    ShutDownToStartMenuMessage(const ShutDownToStartMenuMessage& other) : Messages::Message(other) {}
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077F1B0
void * ShutDownToStartMenuMessage::GetName()
{
    static std::wstring s_name(L"ShutDownToStartMenuMessage");
    return &s_name;
}
