namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Messages {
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
    GameMessage() {}
};
}

class ToggleFullPartySelectMessage : public Messages::GameMessage {
public:
    ToggleFullPartySelectMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message * Create();
};

// FUNCTION: 0x0077D4D0
void * ToggleFullPartySelectMessage::GetName()
{
    static std::wstring s_name(L"ToggleFullPartySelectMessage");
    return &s_name;
}
