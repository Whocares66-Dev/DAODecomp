// Candidate for 0x00607B00 RotatePaperdollCameraMessage::Create. Check: python tools/daocheck.py <this file>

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

class RotatePaperdollCameraMessage : public Messages::Message {
public:
    RotatePaperdollCameraMessage() : unk4(0.0f), unk8(0.0f) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();
    float unk4;
    float unk8;
};

// FUNCTION: 0x00607B00
void * RotatePaperdollCameraMessage::Create()
{
    return new RotatePaperdollCameraMessage();
}
