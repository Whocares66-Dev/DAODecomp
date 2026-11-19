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
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage {
public:
};
}

class GUICursorScrollDownMessage : public Messages::Message {
public:
    GUICursorScrollDownMessage() {}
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

// FUNCTION: 0x0077AD40
void * GUICursorScrollDownMessage::GetName()
{
    static std::wstring s_name(L"GUICursorScrollDownMessage");
    return &s_name;
}
