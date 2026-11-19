namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class SkipCutsceneMessage {
public:
    virtual void* GetName();
};

// FUNCTION: 0x0077EFF0
void* SkipCutsceneMessage::GetName()
{
    static std::wstring s_name(L"SkipCutsceneMessage");
    return &s_name;
}
