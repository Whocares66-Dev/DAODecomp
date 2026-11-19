namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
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

class DisableObjectGlowMessage : public Messages::GameMessage {
public:
    DisableObjectGlowMessage() {}
    DisableObjectGlowMessage(const DisableObjectGlowMessage& other) : Messages::GameMessage(other) {}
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

// FUNCTION: 0x0070C440
void* DisableObjectGlowMessage::Clone()
{
    return new DisableObjectGlowMessage(*this);
}
