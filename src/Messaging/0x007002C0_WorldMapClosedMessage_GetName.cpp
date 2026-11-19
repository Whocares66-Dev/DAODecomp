namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class WorldMapClosedMessage {
public:
    virtual void * GetName();
};

// FUNCTION: 0x007002C0
void * WorldMapClosedMessage::GetName()
{
    static std::wstring s_name(L"WorldMapClosedMessage");
    return &s_name;
}
