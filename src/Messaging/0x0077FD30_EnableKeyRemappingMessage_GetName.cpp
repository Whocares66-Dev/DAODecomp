namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class EnableKeyRemappingMessage {
public:
    virtual void * GetName();
};

// FUNCTION: 0x0077FD30
void * EnableKeyRemappingMessage::GetName()
{
    static std::wstring s_name(L"EnableKeyRemappingMessage");
    return &s_name;
}
