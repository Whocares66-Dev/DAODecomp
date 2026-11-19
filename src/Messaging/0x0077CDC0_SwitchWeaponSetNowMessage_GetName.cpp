namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void* GetType() { return 0; }
};
}

class SwitchWeaponSetNowMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
};

// FUNCTION: 0x0077CDC0
void* SwitchWeaponSetNowMessage::GetName()
{
    static std::wstring s_name(L"SwitchWeaponSetNowMessage");
    return &s_name;
}
