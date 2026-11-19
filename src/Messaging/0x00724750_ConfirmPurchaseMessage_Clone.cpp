// Candidate for 0x00724750 ConfirmPurchaseMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ConfirmPurchaseMessage : public Messages::Message {
public:
    ConfirmPurchaseMessage(const ConfirmPurchaseMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00724750
void * ConfirmPurchaseMessage::Clone()
{
    return new ConfirmPurchaseMessage(*this);
}
