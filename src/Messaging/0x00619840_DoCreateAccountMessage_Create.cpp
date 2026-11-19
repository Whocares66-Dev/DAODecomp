// Candidate for 0x00619840 DoCreateAccountMessage::Create.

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

class DoCreateAccountMessage : public Messages::Message {
public:
    DoCreateAccountMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00619840
Messages::Message* DoCreateAccountMessage::Create()
{
    return new DoCreateAccountMessage();
}
