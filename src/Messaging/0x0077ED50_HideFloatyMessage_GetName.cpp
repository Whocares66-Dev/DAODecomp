namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int unk[7];
};
}

namespace Messages {
class GameMessage {
public:
};
}

class HideFloatyMessage : public Messages::GameMessage {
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

// FUNCTION: 0x0077ED50
void * HideFloatyMessage::GetName()
{
    static std::wstring s_name(L"HideFloatyMessage");
    return &s_name;
}
