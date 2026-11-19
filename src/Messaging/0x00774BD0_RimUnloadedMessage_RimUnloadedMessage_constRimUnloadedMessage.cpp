// Candidate for 0x00774BD0 RimUnloadedMessage::RimUnloadedMessage_copy.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    void * wstring_copy(void *source);
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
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
    RimUnloadedMessage(const RimUnloadedMessage& other);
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

// FUNCTION: 0x00774BD0
RimUnloadedMessage::RimUnloadedMessage(const RimUnloadedMessage& other)
    : Messages::GameMessage(other), name(other.name)
{
}
