namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CharGenEndMessage {
public:
    void* GetName();
};

// FUNCTION: 0x007FC160
void* CharGenEndMessage::GetName()
{
    static std::wstring s_name(L"CharGenEndMessage");
    return &s_name;
}
