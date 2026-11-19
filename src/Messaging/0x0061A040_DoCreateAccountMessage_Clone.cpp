// Candidate for 0x0061A040 DoCreateAccountMessage::Clone.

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

class DoCreateAccountMessage : public Messages::Message {
public:
    DoCreateAccountMessage() {}
    DoCreateAccountMessage(const DoCreateAccountMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x0061A040
void* DoCreateAccountMessage::Clone()
{
    return new DoCreateAccountMessage(*this);
}
