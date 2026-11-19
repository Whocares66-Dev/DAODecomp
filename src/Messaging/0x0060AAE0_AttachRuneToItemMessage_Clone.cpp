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
    Message(const Message& other);
    static int s_instanceCount;
};
class GameMessage : public Message {
public:
};
}

class AttachRuneToItemMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned int runeItemId;
    unsigned int slotIndex;
};

// FUNCTION: 0x0060AAE0
void* AttachRuneToItemMessage::Clone()
{
    return new AttachRuneToItemMessage(*this);
}
