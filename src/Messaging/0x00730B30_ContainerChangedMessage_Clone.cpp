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
    Message(const Message& other);
};
}

class ContainerChangedMessage : public Messages::Message {
public:
    ContainerChangedMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x00730B30
void* ContainerChangedMessage::Clone()
{
    return new ContainerChangedMessage(*this);
}
