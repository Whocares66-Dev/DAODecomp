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
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    void Read_Int_UInt(void* stream);
    int unk4;
};
}

class MessageStream {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(void* value);
    virtual void vf24(void* value);
};

// FUNCTION: 0x007735F0
void Messages::Message::Read_Int_UInt(void* stream)
{
    MessageStream* s = static_cast<MessageStream*>(stream);
    s->vf24(reinterpret_cast<char*>(this) + 4);
    s->vf20(reinterpret_cast<char*>(this) + 8);
}
