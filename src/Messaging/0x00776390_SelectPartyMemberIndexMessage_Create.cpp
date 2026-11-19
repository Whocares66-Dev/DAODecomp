namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

class SelectPartyMemberIndexMessage : public Messages::Message {
public:
    SelectPartyMemberIndexMessage() : Messages::Message() {
    }
    static void* Create();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    unsigned short unk4;
    unsigned char unk6;
};

// FUNCTION: 0x00776390
void* SelectPartyMemberIndexMessage::Create()
{
    SelectPartyMemberIndexMessage* p = new SelectPartyMemberIndexMessage();
    if (p) {
        p->unk4 = 0;
        p->unk6 = 0;
    }
    return p;
}
