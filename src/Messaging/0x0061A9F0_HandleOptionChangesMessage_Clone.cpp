// Candidate for 0x0061A9F0 HandleOptionChangesMessage::Clone.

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

class HandleOptionChangesMessage : public Messages::Message {
public:
    HandleOptionChangesMessage() {}
    HandleOptionChangesMessage(const HandleOptionChangesMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x0061A9F0
void* HandleOptionChangesMessage::Clone()
{
    return new HandleOptionChangesMessage(*this);
}
