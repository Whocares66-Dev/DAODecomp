namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    int field_4;
};
class GameMessage : public Message {
public:
};
}

class SelectCharacterMessage : public Messages::GameMessage {
public:
    SelectCharacterMessage() {
        field_4 = 0;
    }
    static void * Create(void);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

// FUNCTION: 0x00776250
void * SelectCharacterMessage::Create(void)
{
    return new SelectCharacterMessage();
}
