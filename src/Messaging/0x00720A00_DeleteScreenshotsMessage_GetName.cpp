namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class DeleteScreenshotsMessage {
public:
    virtual void * GetName();
};

// FUNCTION: 0x00720A00
void * DeleteScreenshotsMessage::GetName()
{
    static std::wstring s_name(L"DeleteScreenshotsMessage");
    return &s_name;
}
