namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class ShowItemSplitDialogMessage {
public:
    void * GetName();
};
}

// FUNCTION: 0x00609F00
void * GUI::ShowItemSplitDialogMessage::GetName()
{
    static std::wstring s_name(L"ShowItemSplitDialogMessage");
    return &s_name;
}
