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

class PrevPageMessage : public Messages::GameMessage {
public:
    PrevPageMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077A2C0
void * PrevPageMessage::GetName()
{
    static std::wstring s_name(L"PrevPageMessage");
    return &s_name;
}
