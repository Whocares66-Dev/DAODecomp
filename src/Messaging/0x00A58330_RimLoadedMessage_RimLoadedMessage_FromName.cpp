// Candidate for 0x00A58330 RimLoadedMessage::RimLoadedMessage_FromName

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    char pad0[0x14];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
};
class GameMessage : public Message {
public:
};
}

class RimLoadedMessage : public Messages::GameMessage {
public:
    RimLoadedMessage(const std::wstring& name);
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~RimLoadedMessage();
    virtual void Read_UInt(void*stream);
    std::wstring unk4;
};

// FUNCTION: 0x00A58330
RimLoadedMessage::RimLoadedMessage(const std::wstring& name)
    : Messages::GameMessage(), unk4(name)
{
}
