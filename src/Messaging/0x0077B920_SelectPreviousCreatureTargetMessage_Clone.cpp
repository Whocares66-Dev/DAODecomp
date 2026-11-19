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
class GameMessage : public Message {
public:
    GameMessage() {}
    GameMessage(const GameMessage& other) : Message(other) {}
};
}

class SelectPreviousCreatureTargetMessage : public Messages::GameMessage {
public:
    SelectPreviousCreatureTargetMessage() {}
    SelectPreviousCreatureTargetMessage(const SelectPreviousCreatureTargetMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::Message* Create();
};

// FUNCTION: 0x0077B920
void* SelectPreviousCreatureTargetMessage::Clone()
{
    return new SelectPreviousCreatureTargetMessage(*this);
}
