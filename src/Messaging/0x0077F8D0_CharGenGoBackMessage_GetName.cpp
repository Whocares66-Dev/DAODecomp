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
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
};
class GameMessage : public Message {
public:
};
}

class CharGenGoBackMessage : public Messages::GameMessage {
public:
    CharGenGoBackMessage() : Messages::GameMessage() {}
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

// FUNCTION: 0x0077F8D0
void * CharGenGoBackMessage::GetName()
{
    static std::wstring s_name(L"CharGenGoBackMessage");
    return &s_name;
}
