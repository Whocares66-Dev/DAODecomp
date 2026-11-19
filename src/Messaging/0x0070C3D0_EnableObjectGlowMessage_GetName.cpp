namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class EnableObjectGlowMessage {
public:
    virtual void * GetName();
};

// FUNCTION: 0x0070C3D0
void * EnableObjectGlowMessage::GetName()
{
    static std::wstring s_name(L"EnableObjectGlowMessage");
    return &s_name;
}
