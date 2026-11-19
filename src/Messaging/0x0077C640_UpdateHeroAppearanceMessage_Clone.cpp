// Candidate for 0x0077C640 UpdateHeroAppearanceMessage::Clone.

namespace Messages {
class ClassInfo;
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
class GameMessage : public Message {
public:
    virtual void * GetName();
};
}

class UpdateHeroAppearanceMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* stream);
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x0077C640
void * UpdateHeroAppearanceMessage::Clone()
{
    return new UpdateHeroAppearanceMessage(*this);
}
