namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[6];
};
}

namespace Messages {
class GameMessage {
public:
    virtual ~GameMessage() {}
};
}

class CharGenSelectGenderMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
};

// FUNCTION: 0x007348B0
void * CharGenSelectGenderMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectGenderMessage");
    return &s_name;
}
