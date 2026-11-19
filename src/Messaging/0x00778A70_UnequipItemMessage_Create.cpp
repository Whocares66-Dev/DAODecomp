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
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
class GameMessage : public Message {
public:
};
}

class UnequipItemMessage : public Messages::GameMessage {
public:
    UnequipItemMessage() : unk4(0) {}
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~UnequipItemMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
};

// FUNCTION: 0x00778A70
void* UnequipItemMessage::Create()
{
    return new UnequipItemMessage();
}
