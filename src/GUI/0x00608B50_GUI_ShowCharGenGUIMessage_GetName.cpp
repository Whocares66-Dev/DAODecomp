namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class ShowCharGenGUIMessage {
public:
    void* GetName();
};
}

// FUNCTION: 0x00608B50
void* GUI::ShowCharGenGUIMessage::GetName()
{
    static unsigned int s_guard;
    static std::wstring s_name(L"ShowCharGenGUIMessage");
    return &s_name;
}
