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

class PerformAbilityOnPlayerMessage : public Messages::GameMessage {
public:
    PerformAbilityOnPlayerMessage() {
        field4 = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int field4;
};

// FUNCTION: 0x00778390
void* PerformAbilityOnPlayerMessage::Create()
{
    return new PerformAbilityOnPlayerMessage();
}
