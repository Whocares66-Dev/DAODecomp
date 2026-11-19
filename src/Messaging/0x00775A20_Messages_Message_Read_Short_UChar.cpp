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
    void Read_Int(void* stream);
    void Read_Short_UChar(void* stream);
    int unk4;
};
}

class MessageStream {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28();
    virtual void ReadA(void* p);
    virtual void ReadB(void* p);
};

// FUNCTION: 0x00775A20
void Messages::Message::Read_Short_UChar(void* stream)
{
    MessageStream* s = (MessageStream*)stream;
    s->ReadA((char*)this + 4);
    s->ReadB((char*)this + 6);
}
