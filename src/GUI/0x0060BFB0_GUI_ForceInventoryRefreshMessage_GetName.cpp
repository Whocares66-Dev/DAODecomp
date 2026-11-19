// Candidate for 0x0060BFB0 GUI::ForceInventoryRefreshMessage::GetName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class ForceInventoryRefreshMessage {
public:
    void* GetName();
};
}

// FUNCTION: 0x0060BFB0
void* GUI::ForceInventoryRefreshMessage::GetName()
{
    static std::wstring s_name(L"ForceInventoryRefreshMessage");
    return &s_name;
}
