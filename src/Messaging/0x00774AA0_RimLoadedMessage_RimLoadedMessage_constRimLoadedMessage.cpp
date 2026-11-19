// Candidate for 0x00774AA0 RimLoadedMessage::RimLoadedMessage_copy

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
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
};
}

class RimLoadedMessage : public Messages::Message {
public:
    RimLoadedMessage();
    RimLoadedMessage(const RimLoadedMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void*stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring unk4;
};

// FUNCTION: 0x00774AA0
RimLoadedMessage::RimLoadedMessage(const RimLoadedMessage& other)
    : Messages::Message(other), unk4(other.unk4)
{
}
