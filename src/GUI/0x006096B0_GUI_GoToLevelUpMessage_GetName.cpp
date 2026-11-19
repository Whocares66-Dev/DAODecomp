namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class GoToLevelUpMessage {
public:
    void* GetName();
};
}

// FUNCTION: 0x006096B0
void* GUI::GoToLevelUpMessage::GetName()
{
    static std::wstring s_name(L"GoToLevelUpMessage");
    return &s_name;
}
