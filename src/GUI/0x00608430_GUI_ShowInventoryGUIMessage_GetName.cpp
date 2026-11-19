namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class ShowInventoryGUIMessage {
public:
    void * GetName();
};
}

// FUNCTION: 0x00608430
void * GUI::ShowInventoryGUIMessage::GetName()
{
    static std::wstring s_name(L"ShowInventoryGUIMessage");
    return &s_name;
}
