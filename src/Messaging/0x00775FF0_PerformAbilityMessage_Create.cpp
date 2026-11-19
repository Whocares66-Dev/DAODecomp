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

class PerformAbilityMessage : public Messages::GameMessage {
public:
    PerformAbilityMessage() : unk4(0), unk8(0), unkC(0) {}
    static void* Create();
    void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x00775FF0
void* PerformAbilityMessage::Create()
{
    return new PerformAbilityMessage();
}
