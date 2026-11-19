// Candidate for 0x007EB0F0 BuyItemMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class BuyItemMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned int creatureId;
    unsigned int itemId;
    int count;
};

// FUNCTION: 0x007EB0F0
void* BuyItemMessage::Clone()
{
    return new BuyItemMessage(*this);
}
