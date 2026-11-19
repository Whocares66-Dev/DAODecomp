namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class GoToForumsMessage {
public:
    void* GetName();
};
}

// FUNCTION: 0x00609A40
void* GUI::GoToForumsMessage::GetName()
{
    static std::wstring s_name(L"GoToForumsMessage");
    return &s_name;
}
