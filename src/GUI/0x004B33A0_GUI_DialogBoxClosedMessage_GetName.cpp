namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class DialogBoxClosedMessage {
public:
    virtual void* GetName();
};
}

// FUNCTION: 0x004B33A0
void* GUI::DialogBoxClosedMessage::GetName()
{
    static std::wstring s_name(L"DialogBoxClosedMessage");
    return &s_name;
}
