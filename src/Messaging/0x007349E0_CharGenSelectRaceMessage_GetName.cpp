namespace std {
struct wstring {
    char pad0[0x1c];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};

class Message : public GameMessage {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
}

class CharGenSelectRaceMessage : public Messages::Message {
public:
    CharGenSelectRaceMessage();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

// FUNCTION: 0x007349E0
void * CharGenSelectRaceMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectRaceMessage");
    return &s_name;
}
