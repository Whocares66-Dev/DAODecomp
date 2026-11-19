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
};
class GameMessage : public Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};
}

class PerformAbilityOnSelectedTargetMessage : public Messages::GameMessage {
public:
    PerformAbilityOnSelectedTargetMessage(const PerformAbilityOnSelectedTargetMessage& other) : Messages::GameMessage(other) {}
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0077EA40
void * PerformAbilityOnSelectedTargetMessage::Clone()
{
    return new PerformAbilityOnSelectedTargetMessage(*this);
}
