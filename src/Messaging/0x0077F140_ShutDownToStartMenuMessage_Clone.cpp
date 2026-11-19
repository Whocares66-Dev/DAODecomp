namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
};
}

class ShutDownToStartMenuMessage : public Messages::Message {
public:
    ShutDownToStartMenuMessage() {}
    ShutDownToStartMenuMessage(const ShutDownToStartMenuMessage& other) : Messages::Message(other) {}
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077F140
void * ShutDownToStartMenuMessage::Clone()
{
    return new ShutDownToStartMenuMessage(*this);
}
