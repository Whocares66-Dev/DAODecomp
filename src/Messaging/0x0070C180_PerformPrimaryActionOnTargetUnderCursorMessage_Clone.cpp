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
};
}

class PerformPrimaryActionOnTargetUnderCursorMessage : public Messages::GameMessage {
public:
    PerformPrimaryActionOnTargetUnderCursorMessage() {}
    PerformPrimaryActionOnTargetUnderCursorMessage(const PerformPrimaryActionOnTargetUnderCursorMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0070C180
void * PerformPrimaryActionOnTargetUnderCursorMessage::Clone()
{
    return new PerformPrimaryActionOnTargetUnderCursorMessage(*this);
}
