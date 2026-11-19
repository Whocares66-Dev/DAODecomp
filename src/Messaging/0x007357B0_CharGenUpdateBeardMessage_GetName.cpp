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

class Message : public GameMessage {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
}

class CharGenUpdateBeardMessage : public Messages::Message {
public:
    CharGenUpdateBeardMessage();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);

    float unk4;
};

// FUNCTION: 0x007357B0
void * CharGenUpdateBeardMessage::GetName()
{
    static std::wstring s_name(L"CharGenUpdateBeardMessage");
    return &s_name;
}
