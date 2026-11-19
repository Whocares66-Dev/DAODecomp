namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ImportHeroMessage : public Messages::Message {
public:
    ImportHeroMessage() : unk4(0), unk8(0) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();

    int unk4;
    int unk8;
};

// FUNCTION: 0x00778040
void * ImportHeroMessage::Create()
{
    return new ImportHeroMessage();
}
