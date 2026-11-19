// Candidate for 0x00776470 ToggleHoldPartyMessage::Create.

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

class ToggleHoldPartyMessage : public Messages::GameMessage {
public:
    ToggleHoldPartyMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

void* operator_new(unsigned int size);

// FUNCTION: 0x00776470
void * ToggleHoldPartyMessage::Create()
{
    return new ToggleHoldPartyMessage();
}
