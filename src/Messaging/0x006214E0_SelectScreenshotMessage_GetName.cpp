namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SelectScreenshotMessage {
public:
    void* GetName();
};

// FUNCTION: 0x006214E0
void* SelectScreenshotMessage::GetName()
{
    static std::wstring s_name(L"SelectScreenshotMessage");
    return &s_name;
}
