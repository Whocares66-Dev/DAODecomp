namespace Messages {
class Message {
public:
    Message();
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
    PerformSecondaryActionOnTargetMessage() {}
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

void* operator_new(unsigned int size);

// FUNCTION: 0x00776BA0
void* PerformSecondaryActionOnTargetMessage::Create()
{
    return new PerformSecondaryActionOnTargetMessage();
}
