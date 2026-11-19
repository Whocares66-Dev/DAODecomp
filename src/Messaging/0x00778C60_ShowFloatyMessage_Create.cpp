namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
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

class ShowFloatyMessage : public Messages::GameMessage {
public:
    ShowFloatyMessage() : Messages::GameMessage() {
        unk4 = 0;
    }
    ShowFloatyMessage(const ShowFloatyMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x00778C60
void* ShowFloatyMessage_Create()
{
    return new ShowFloatyMessage();
}
