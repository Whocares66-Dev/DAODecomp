namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf10();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};

class GameMessage : public Message {
public:
};
}

class PerformAbilityOnPlayerMessage : public Messages::GameMessage {
public:
    PerformAbilityOnPlayerMessage(const PerformAbilityOnPlayerMessage& other)
        : Messages::GameMessage(other) {
        field4 = other.field4;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int field4;
};

// FUNCTION: 0x0077EB20
void* PerformAbilityOnPlayerMessage::Clone()
{
    return new PerformAbilityOnPlayerMessage(*this);
}
