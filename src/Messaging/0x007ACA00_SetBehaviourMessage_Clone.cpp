// Candidate for 0x007ACA00 SetBehaviourMessage::Clone. Check: python tools/daocheck.py <this file>

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetBehaviourMessage : public Messages::Message {
public:
    SetBehaviourMessage(const SetBehaviourMessage& other) : Messages::Message(other) {
        field4 = other.field4;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    int field4;
};

// FUNCTION: 0x007ACA00
void* SetBehaviourMessage::Clone()
{
    return new SetBehaviourMessage(*this);
}
