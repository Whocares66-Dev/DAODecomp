// Candidate for 0x00724630 ConfirmPurchaseMessage::Create.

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

class ConfirmPurchaseMessage : public Messages::Message {
public:
    ConfirmPurchaseMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ConfirmPurchaseMessage * Create();
};

// FUNCTION: 0x00724630
ConfirmPurchaseMessage * ConfirmPurchaseMessage::Create()
{
    return new ConfirmPurchaseMessage();
}
