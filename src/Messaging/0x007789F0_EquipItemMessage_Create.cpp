namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
    GameMessage() : Message() {}
};
}

class EquipItemMessage : public Messages::GameMessage {
public:
    EquipItemMessage() : Messages::GameMessage()
    {
        field4 = 0;
        field8 = 0;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void* Create();

    int field4;
    int field8;
};

// FUNCTION: 0x007789F0
void* EquipItemMessage::Create()
{
    return new EquipItemMessage();
}
