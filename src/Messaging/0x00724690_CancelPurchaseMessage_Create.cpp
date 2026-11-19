// Candidate for 0x00724690 CancelPurchaseMessage::Create.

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

class CancelPurchaseMessage : public Messages::Message {
public:
    CancelPurchaseMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00724690
Messages::Message* CancelPurchaseMessage::Create()
{
    return new CancelPurchaseMessage();
}
