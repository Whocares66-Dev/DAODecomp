namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class StoreChangedMessage {
public:
    virtual void* GetName();
};

// FUNCTION: 0x00729220
void* StoreChangedMessage::GetName()
{
    static std::wstring s_name(L"StoreChangedMessage");
    return &s_name;
}
