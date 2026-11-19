namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class StopDraggingMessage {
public:
    virtual void* GetName();
};
}

// FUNCTION: 0x0060A290
void* GUI::StopDraggingMessage::GetName()
{
    static std::wstring s_name(L"StopDraggingMessage");
    return &s_name;
}
