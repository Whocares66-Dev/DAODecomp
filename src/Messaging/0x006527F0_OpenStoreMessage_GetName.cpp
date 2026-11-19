namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class OpenStoreMessage {
public:
    virtual void* GetName();
};

// FUNCTION: 0x006527F0
void* OpenStoreMessage::GetName()
{
    static std::wstring s_name(L"OpenStoreMessage");
    return &s_name;
}
