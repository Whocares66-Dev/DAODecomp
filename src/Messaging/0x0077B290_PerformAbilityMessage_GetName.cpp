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

class PerformAbilityMessage : public Messages::GameMessage {
public:
    void* GetName();
};

// FUNCTION: 0x0077B290
void* PerformAbilityMessage::GetName()
{
    static std::wstring s_name(L"PerformAbilityMessage");
    return &s_name;
}
