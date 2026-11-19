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
    void Read_Bool(void* stream);
    void Read_WString_UInt(void* stream);
    int unk4;
    int unk8[6];
    int unk20;
};
}

class MessageStream {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void ReadWString(void* value);
    virtual void vf18();
    virtual void vf1C();
    virtual void ReadUInt(void* value);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void ReadValue(void* value);
};

// FUNCTION: 0x00775D50
void Messages::Message::Read_WString_UInt(void* stream)
{
    MessageStream* s = static_cast<MessageStream*>(stream);
    s->ReadWString(&this->unk4);
    s->ReadUInt(&this->unk20);
}
