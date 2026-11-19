namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class RightThumbstickMessage {
public:
    virtual void* GetName();
};

// FUNCTION: 0x0077F370
void* RightThumbstickMessage::GetName()
{
    static std::wstring s_name(L"RightThumbstickMessage");
    return &s_name;
}
