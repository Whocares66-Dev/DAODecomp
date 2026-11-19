namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void *stream);
};
}

class CharGenSelectGenderMessage : public Messages::Message {
public:
    CharGenSelectGenderMessage() : Messages::Message() {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
        unk10 = 0;
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    static void * Create();
};

// FUNCTION: 0x00735B90
void * CharGenSelectGenderMessage::Create()
{
    return new CharGenSelectGenderMessage();
}
