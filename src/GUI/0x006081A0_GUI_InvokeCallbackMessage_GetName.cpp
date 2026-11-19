namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int buf[5];
};
}

namespace Messages {
class Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* ar);
};
class GameMessage : public Message {
public:
};
}

namespace GUI {
class InvokeCallbackMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
};
}

// FUNCTION: 0x006081A0
void* GUI::InvokeCallbackMessage::GetName()
{
    static std::wstring s_name(L"InvokeCallbackMessage");
    return &s_name;
}
