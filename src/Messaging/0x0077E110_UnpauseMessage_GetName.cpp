namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class UnpauseMessage : public Messages::GameMessage {
public:
    UnpauseMessage() {}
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

// FUNCTION: 0x0077E110
void * UnpauseMessage::GetName()
{
    static std::wstring s_name(L"UnpauseMessage");
    return &s_name;
}
