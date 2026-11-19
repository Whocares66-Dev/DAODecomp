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

class SelectPartyMemberIndexMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* stream);
};

// FUNCTION: 0x0070BD00
void* SelectPartyMemberIndexMessage::GetName()
{
    static std::wstring s_name(L"SelectPartyMemberIndexMessage");
    return &s_name;
}
