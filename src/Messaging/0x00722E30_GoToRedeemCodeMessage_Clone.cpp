// Candidate for 0x00722E30 GoToRedeemCodeMessage::Clone.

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

class GoToRedeemCodeMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

void* operator_new(unsigned int size);

// FUNCTION: 0x00722E30
void * GoToRedeemCodeMessage::Clone()
{
    return new GoToRedeemCodeMessage(*this);
}
