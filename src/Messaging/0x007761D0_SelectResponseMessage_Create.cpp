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
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
class GameMessage : public Message {
public:
};
}

class SelectResponseMessage : public Messages::GameMessage {
public:
    SelectResponseMessage() : unk4(0) {}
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
    int unk4;
};

// FUNCTION: 0x007761D0
void* SelectResponseMessage::Create()
{
    SelectResponseMessage* p = new SelectResponseMessage();
    return p;
}
