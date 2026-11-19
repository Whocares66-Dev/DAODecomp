// Candidate for 0x00619F10 BeginAccountCreationFlowMessage::Clone.

struct ClassInfo {
    void* name;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

namespace Messages {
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
}

class BeginAccountCreationFlowMessage : public Messages::Message {
public:
    BeginAccountCreationFlowMessage() : Messages::Message() {}
    BeginAccountCreationFlowMessage(const BeginAccountCreationFlowMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00619F10
void* BeginAccountCreationFlowMessage::Clone()
{
    return new BeginAccountCreationFlowMessage(*this);
}
