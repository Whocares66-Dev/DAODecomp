// Candidate for 0x00779770 SubmitPartyChangesMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class SubmitPartyChangesMessage : public Messages::GameMessage {
public:
    SubmitPartyChangesMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message * Create();
};

// FUNCTION: 0x00779770
Messages::Message * SubmitPartyChangesMessage::Create()
{
    return new SubmitPartyChangesMessage();
}
