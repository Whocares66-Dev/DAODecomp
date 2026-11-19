// Candidate for 0x0077DD20 MakeDonationMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual ~Message();
};
class GameMessage : public Message {
public:
};
}

class MakeDonationMessage : public Messages::GameMessage {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
};

// FUNCTION: 0x0077DD20
void * MakeDonationMessage::Clone()
{
    return new MakeDonationMessage(*this);
}
