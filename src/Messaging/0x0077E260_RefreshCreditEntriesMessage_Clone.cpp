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

class RefreshCreditEntriesMessage : public Messages::GameMessage {
public:
    RefreshCreditEntriesMessage() {}
    RefreshCreditEntriesMessage(const RefreshCreditEntriesMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x0077E260
void * RefreshCreditEntriesMessage::Clone()
{
    return new RefreshCreditEntriesMessage(*this);
}
