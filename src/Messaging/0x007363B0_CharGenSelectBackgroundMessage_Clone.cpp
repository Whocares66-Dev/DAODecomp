// Candidate for 0x007363B0 CharGenSelectBackgroundMessage::Clone.

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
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
    CharGenSelectBackgroundMessage();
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
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

// FUNCTION: 0x007363B0
void * CharGenSelectBackgroundMessage::Clone()
{
    return new CharGenSelectBackgroundMessage(*this);
}
