namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class GoToJournalPRCTabMessage {
public:
    void* GetName();
};
}

// FUNCTION: 0x00609420
void* GUI::GoToJournalPRCTabMessage::GetName()
{
    static std::wstring s_name(L"GoToJournalPRCTabMessage");
    return &s_name;
}
