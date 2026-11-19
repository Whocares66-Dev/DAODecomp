// Candidate for 0x007306D0 PartyBackpackChangedMessage::Create.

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
}

class PartyBackpackChangedMessage : public Messages::Message {
public:
    PartyBackpackChangedMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x007306D0
void* PartyBackpackChangedMessage::Create()
{
    return new PartyBackpackChangedMessage();
}
