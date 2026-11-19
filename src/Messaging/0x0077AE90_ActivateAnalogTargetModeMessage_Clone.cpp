namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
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
    GameMessage(const GameMessage& other) : Message(other) {}
};
}

void* operator_new(unsigned int size);

class ActivateAnalogTargetModeMessage : public Messages::GameMessage {
public:
    ActivateAnalogTargetModeMessage(const ActivateAnalogTargetModeMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message * Create();
};

// FUNCTION: 0x0077AE90
void * ActivateAnalogTargetModeMessage::Clone()
{
    return new ActivateAnalogTargetModeMessage(*this);
}
