// Candidate for 0x00619A20 HandleOptionChangesMessage::Create.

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

class HandleOptionChangesMessage : public Messages::Message {
public:
    HandleOptionChangesMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00619A20
Messages::Message* HandleOptionChangesMessage::Create()
{
    return new HandleOptionChangesMessage();
}
