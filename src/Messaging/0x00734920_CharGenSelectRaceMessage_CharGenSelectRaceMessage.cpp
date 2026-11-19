// Candidate for 0x00734920 CharGenSelectRaceMessage::CharGenSelectRaceMessage.

namespace Messages {
class GameMessage {
public:
};

class Message : public GameMessage {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
}

class CharGenSelectRaceMessage : public Messages::Message {
public:
    CharGenSelectRaceMessage();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

// FUNCTION: 0x00734920
CharGenSelectRaceMessage::CharGenSelectRaceMessage()
{
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
}
