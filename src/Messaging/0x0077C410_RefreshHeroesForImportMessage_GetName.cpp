namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class RefreshHeroesForImportMessage : public Messages::GameMessage {
public:
    RefreshHeroesForImportMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077C410
void * RefreshHeroesForImportMessage::GetName()
{
    static std::wstring s_name(L"RefreshHeroesForImportMessage");
    return &s_name;
}
