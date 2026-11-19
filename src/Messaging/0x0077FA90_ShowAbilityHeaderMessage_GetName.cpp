namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class ShowAbilityHeaderMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void*stream);
};

// FUNCTION: 0x0077FA90
void * ShowAbilityHeaderMessage::GetName()
{
    static std::wstring s_name(L"ShowAbilityHeaderMessage");
    return &s_name;
}
