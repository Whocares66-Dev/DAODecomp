namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SelectPreviousCharacterMessage : public Messages::Message {
public:
    SelectPreviousCharacterMessage() {}
    static void * Create();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00776330
void * SelectPreviousCharacterMessage::Create()
{
    return new SelectPreviousCharacterMessage();
}
