namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
};
}

class PerformSecondaryActionOnTargetUnderCursorMessage : public Messages::GameMessage {
public:
    PerformSecondaryActionOnTargetUnderCursorMessage() {}
    PerformSecondaryActionOnTargetUnderCursorMessage(const PerformSecondaryActionOnTargetUnderCursorMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
    static Messages::Message* Create();
};

// FUNCTION: 0x0077E960
void * PerformSecondaryActionOnTargetUnderCursorMessage::Clone()
{
    return new PerformSecondaryActionOnTargetUnderCursorMessage(*this);
}
