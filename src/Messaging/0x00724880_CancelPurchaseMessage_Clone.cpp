// Candidate for 0x00724880 CancelPurchaseMessage::Clone.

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
}

class CancelPurchaseMessage : public Messages::Message {
public:
    CancelPurchaseMessage() {}
    CancelPurchaseMessage(const CancelPurchaseMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00724880
void* CancelPurchaseMessage::Clone()
{
    return new CancelPurchaseMessage(*this);
}
