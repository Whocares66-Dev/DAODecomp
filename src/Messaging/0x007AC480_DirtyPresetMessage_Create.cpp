// Candidate for 0x007AC480 DirtyPresetMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class DirtyPresetMessage : public Messages::Message {
public:
    DirtyPresetMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x007AC480
void * DirtyPresetMessage::Create()
{
    DirtyPresetMessage* p = new DirtyPresetMessage();
    return p;
}
