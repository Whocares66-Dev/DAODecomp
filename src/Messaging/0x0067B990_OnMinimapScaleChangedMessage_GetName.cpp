namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class OnMinimapScaleChangedMessage {
public:
    virtual void* GetName();
};

// FUNCTION: 0x0067B990
void* OnMinimapScaleChangedMessage::GetName()
{
    static std::wstring s_name(L"OnMinimapScaleChangedMessage");
    return &s_name;
}
