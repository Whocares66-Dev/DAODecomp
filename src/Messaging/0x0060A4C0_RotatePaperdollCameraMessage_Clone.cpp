// Candidate for 0x0060A4C0 RotatePaperdollCameraMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class RotatePaperdollCameraMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    float unk4;
    float unk8;
};

// FUNCTION: 0x0060A4C0
void * RotatePaperdollCameraMessage::Clone()
{
    return new RotatePaperdollCameraMessage(*this);
}
