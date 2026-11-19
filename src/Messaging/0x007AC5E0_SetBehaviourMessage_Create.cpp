namespace Messages {
class Message {
public:
    Message();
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
    SetBehaviourMessage() : Messages::Message() {
        field4 = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    int field4;
};

// FUNCTION: 0x007AC5E0
void* SetBehaviourMessage::Create()
{
    return new SetBehaviourMessage();
}
