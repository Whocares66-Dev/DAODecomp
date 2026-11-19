// Candidate for 0x00607A90 RotatePaperdollRightMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
};
}

class RotatePaperdollRightMessage : public Messages::Message {
public:
    RotatePaperdollRightMessage() : Messages::Message() { unk4 = 0.0f; }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    static void * Create();
    float unk4;
};

// FUNCTION: 0x00607A90
void * RotatePaperdollRightMessage::Create()
{
    return new RotatePaperdollRightMessage();
}
