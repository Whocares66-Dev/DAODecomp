namespace Messages {
class Message {
public:
    Message();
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
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x00778FC0
void * ShutDownToStartMenuMessage::Create()
{
    return new ShutDownToStartMenuMessage();
}
