namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void * GetName() = 0;
};
}

class RefreshCreditEntriesMessage : public Messages::GameMessage {
public:
    RefreshCreditEntriesMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077E2D0
void * RefreshCreditEntriesMessage::GetName()
{
    static std::wstring s_name(L"RefreshCreditEntriesMessage");
    return &s_name;
}
