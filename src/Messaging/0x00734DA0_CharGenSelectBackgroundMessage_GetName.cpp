namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CharGenSelectBackgroundMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

// FUNCTION: 0x00734DA0
void * CharGenSelectBackgroundMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectBackgroundMessage");
    return &s_name;
}
