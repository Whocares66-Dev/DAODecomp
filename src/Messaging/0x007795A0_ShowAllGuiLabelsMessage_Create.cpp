namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vfC();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class ShowAllGuiLabelsMessage : public Messages::GameMessage {
public:
    ShowAllGuiLabelsMessage() {
        unk4 = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
};

// FUNCTION: 0x007795A0
void* ShowAllGuiLabelsMessage::Create()
{
    return new ShowAllGuiLabelsMessage();
}
