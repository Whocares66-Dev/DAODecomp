namespace Messages {
class GameMessage {
public:
};

class Message : public GameMessage {
public:
    Message();
    Message(const Message& other);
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

// FUNCTION: 0x00736230
void * CharGenSelectRaceMessage::Clone()
{
    return new CharGenSelectRaceMessage(*this);
}
