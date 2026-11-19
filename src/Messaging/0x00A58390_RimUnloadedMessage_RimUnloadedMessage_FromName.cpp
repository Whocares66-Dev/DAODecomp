// Candidate for 0x00A58390 RimUnloadedMessage::RimUnloadedMessage_FromName.

namespace std {
class wstring {
public:
    void * wstring_copy(void *source);
};
}

namespace Messages {
class Message {
public:
    Message();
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
    RimUnloadedMessage(void *name);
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
    char pad4[0x18];
};

// FUNCTION: 0x00A58390
RimUnloadedMessage::RimUnloadedMessage(void *name)
{
    ((std::wstring *)((char *)this + 4))->wstring_copy(name);
}
