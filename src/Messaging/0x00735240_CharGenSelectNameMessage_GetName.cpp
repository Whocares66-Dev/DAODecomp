namespace std {
struct wstring {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CharGenSelectNameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x00735240
void * CharGenSelectNameMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectNameMessage");
    return &s_name;
}
