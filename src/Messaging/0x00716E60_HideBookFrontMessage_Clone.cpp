// Candidate for 0x00716E60 HideBookFrontMessage::Clone.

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

class HideBookFrontMessage : public Messages::Message {
public:
    HideBookFrontMessage(const HideBookFrontMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00716E60
void * HideBookFrontMessage::Clone()
{
    return new HideBookFrontMessage(*this);
}
