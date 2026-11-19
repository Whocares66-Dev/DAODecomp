// Candidate for 0x00774B10 RimUnloadedMessage::RimUnloadedMessage.

namespace std {
struct wstring {
    wstring();
    ~wstring();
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
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class RimUnloadedMessage : public Messages::GameMessage {
public:
    RimUnloadedMessage();
    virtual void vf1C();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~RimUnloadedMessage();
    virtual void Read_UInt(void* stream);
    std::wstring name;
};

// FUNCTION: 0x00774B10
RimUnloadedMessage::RimUnloadedMessage()
{
}
