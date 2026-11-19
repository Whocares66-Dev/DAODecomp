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

class GUICursorRightButtonUpMessage : public Messages::Message {
public:
    GUICursorRightButtonUpMessage() {}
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

// FUNCTION: 0x00777100
void * GUICursorRightButtonUpMessage::Create()
{
    return new GUICursorRightButtonUpMessage();
}
