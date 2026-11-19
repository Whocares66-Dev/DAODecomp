namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf20();
    virtual ~Message();
    virtual void vf28();
};
class GameMessage : public Message {
public:
};
}

class LoadPresetMessage : public Messages::GameMessage {
public:
    LoadPresetMessage() : Messages::GameMessage() {
        unk4 = 0;
        unk8 = 0;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);

    int unk4;
    int unk8;
};

// FUNCTION: 0x007AC4E0
void* LoadPresetMessage::Create()
{
    return new LoadPresetMessage();
}
