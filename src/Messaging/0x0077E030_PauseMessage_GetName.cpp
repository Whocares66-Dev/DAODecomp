namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
};
class GameMessage : public Message {
public:
};
}

class PauseMessage : public Messages::GameMessage {
public:
    PauseMessage() {}
    virtual void vf18();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x0077E030
void * PauseMessage::GetName()
{
    static std::wstring s_name(L"PauseMessage");
    return &s_name;
}
