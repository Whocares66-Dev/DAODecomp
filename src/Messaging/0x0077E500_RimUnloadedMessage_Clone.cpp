// Candidate for 0x0077E500 RimUnloadedMessage::Clone.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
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
    int pad0[6];
};

// FUNCTION: 0x0077E500
void * RimUnloadedMessage::Clone()
{
    return new RimUnloadedMessage(*this);
}
