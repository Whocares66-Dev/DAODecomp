namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class LeftThumbstickMessage {
public:
    virtual void * GetName();
};

// FUNCTION: 0x0077F290
void * LeftThumbstickMessage::GetName()
{
    static std::wstring s_name(L"LeftThumbstickMessage");
    return &s_name;
}
