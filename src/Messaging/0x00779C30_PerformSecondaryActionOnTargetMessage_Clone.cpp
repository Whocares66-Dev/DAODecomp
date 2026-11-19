namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
};
class GameMessage : public Message {
public:
};
}

class PerformSecondaryActionOnTargetMessage : public Messages::GameMessage {
public:
    PerformSecondaryActionOnTargetMessage(const PerformSecondaryActionOnTargetMessage& other) : Messages::GameMessage(other) {}
    virtual void vf18();
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x00779C30
void* PerformSecondaryActionOnTargetMessage::Clone()
{
    return new PerformSecondaryActionOnTargetMessage(*this);
}
