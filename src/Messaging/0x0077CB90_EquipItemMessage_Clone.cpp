namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
    GameMessage(const GameMessage& other) : Message(other) {}
};
}

class EquipItemMessage : public Messages::GameMessage {
public:
    EquipItemMessage(const EquipItemMessage& other) : Messages::GameMessage(other)
    {
        field4 = other.field4;
        field8 = other.field8;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int field4;
    int field8;
};

// FUNCTION: 0x0077CB90
void* EquipItemMessage::Clone()
{
    return new EquipItemMessage(*this);
}
