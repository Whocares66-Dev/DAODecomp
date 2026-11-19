namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SavePresetMessage {
public:
    virtual void * GetName();
};

// FUNCTION: 0x007AC990
void * SavePresetMessage::GetName()
{
    static std::wstring s_name(L"SavePresetMessage");
    return &s_name;
}
