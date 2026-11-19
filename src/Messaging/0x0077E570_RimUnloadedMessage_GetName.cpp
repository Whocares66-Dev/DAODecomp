// Candidate for 0x0077E570 RimUnloadedMessage::GetName.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
};
class GameMessage : public Message {
public:
};
}

class RimUnloadedMessage : public Messages::GameMessage {
public:
    virtual void vf1C();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~RimUnloadedMessage();
    virtual void Read_UInt(void *stream);
    std::wstring name;
};

// FUNCTION: 0x0077E570
void * RimUnloadedMessage::GetName()
{
    static std::wstring s_name(L"RimUnloadedMessage");
    return &s_name;
}
