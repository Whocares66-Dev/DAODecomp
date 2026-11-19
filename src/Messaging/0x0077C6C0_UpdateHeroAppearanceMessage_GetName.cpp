namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void * GetName();
};
}

class UpdateHeroAppearanceMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* stream);
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x0077C6C0
void * UpdateHeroAppearanceMessage::GetName()
{
    static std::wstring s_name(L"UpdateHeroAppearanceMessage");
    return &s_name;
}
