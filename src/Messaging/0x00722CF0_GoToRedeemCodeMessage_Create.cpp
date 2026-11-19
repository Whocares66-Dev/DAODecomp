// Candidate for 0x00722CF0 GoToRedeemCodeMessage::Create.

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

class GoToRedeemCodeMessage : public Messages::Message {
public:
    GoToRedeemCodeMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

void* operator_new(unsigned int size);

// FUNCTION: 0x00722CF0
void * GoToRedeemCodeMessage::Create()
{
    return new GoToRedeemCodeMessage();
}
