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

class CancelAbilityTargetingMessage : public Messages::GameMessage {
public:
    CancelAbilityTargetingMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077E8F0
void * CancelAbilityTargetingMessage::GetName()
{
    static std::wstring s_name(L"CancelAbilityTargetingMessage");
    return &s_name;
}
