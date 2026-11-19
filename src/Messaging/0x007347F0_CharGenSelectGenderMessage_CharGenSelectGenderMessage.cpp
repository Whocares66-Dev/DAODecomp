// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ; score 4 from one reference problem. Message slot +0x10 at 0x007FBE20 is the library's Messages::Message::`scalar deleting destructor'; the derived class's implicit virtual destructor is folded onto that same address, so the vftable check names it CharGenSelectGenderMessage::scalar deleting destructor. Declared Message with `virtual ~Message() {}` (slot 4) and the derived class has no destructor of its own; the name cannot be made to agree without a fake declaration. NAME: 0x007FBE20 is the Message base's scalar deleting destructor, so the vftable note for this class may be a library naming issue. Other refs ok.
// Candidate for 0x007347F0 CharGenSelectGenderMessage::CharGenSelectGenderMessage.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void *stream);
};
}

class CharGenSelectGenderMessage : public Messages::Message {
public:
    CharGenSelectGenderMessage();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

// FUNCTION: 0x007347F0
CharGenSelectGenderMessage::CharGenSelectGenderMessage()
{
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
}
