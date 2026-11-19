namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class GUICursorLeftButtonUpMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077A480
void * GUICursorLeftButtonUpMessage::GetName()
{
    static std::wstring s_name(L"GUICursorLeftButtonUpMessage");
    return &s_name;
}
