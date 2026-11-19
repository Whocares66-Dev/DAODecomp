namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};

class GameMessage : public Message {
public:
};
}

class IsValidTargetMessage : public Messages::GameMessage {
public:
    IsValidTargetMessage() {
        unk4 = 0;
    }
    static void* Create();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned char unk4;
};

// FUNCTION: 0x007775E0
void* IsValidTargetMessage::Create()
{
    return new IsValidTargetMessage();
}
