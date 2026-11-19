// Candidate for 0x00607A20 RotatePaperdollLeftMessage::Create.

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

class RotatePaperdollLeftMessage : public Messages::Message {
public:
    RotatePaperdollLeftMessage() : unk4(0) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    static void * Create();
    float unk4;
};

// FUNCTION: 0x00607A20
void * RotatePaperdollLeftMessage::Create()
{
    return new RotatePaperdollLeftMessage();
}
