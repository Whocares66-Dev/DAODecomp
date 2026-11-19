// Candidate for 0x0077C9D0 AcquireAllItemsMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class AcquireAllItemsMessage : public Messages::GameMessage {
public:
    AcquireAllItemsMessage(const AcquireAllItemsMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x0077C9D0
void * AcquireAllItemsMessage::Clone()
{
    AcquireAllItemsMessage* p = new AcquireAllItemsMessage(*this);
    return p;
}
