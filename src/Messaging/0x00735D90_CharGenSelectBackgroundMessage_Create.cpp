// Candidate for 0x00735D90 CharGenSelectBackgroundMessage::Create.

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

class CharGenSelectBackgroundMessage : public Messages::Message {
public:
    CharGenSelectBackgroundMessage() {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
        unk10 = 0;
    }
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void* Create();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

// FUNCTION: 0x00735D90
void* CharGenSelectBackgroundMessage::Create()
{
    CharGenSelectBackgroundMessage* p = new CharGenSelectBackgroundMessage();
    return p;
}
