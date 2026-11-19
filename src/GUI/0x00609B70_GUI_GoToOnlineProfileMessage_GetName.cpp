namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class GoToOnlineProfileMessage {
public:
    void* GetName();
};
}

// FUNCTION: 0x00609B70
void* GUI::GoToOnlineProfileMessage::GetName()
{
    static std::wstring s_name(L"GoToOnlineProfileMessage");
    return &s_name;
}
