// Candidate for 0x006196E0 BeginAccountCreationFlowMessage::Create.

struct ClassInfo {
    void* name;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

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
    static ClassInfo s_classInfo;
};
}

class BeginAccountCreationFlowMessage : public Messages::Message {
public:
    BeginAccountCreationFlowMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x006196E0
void * __cdecl BeginAccountCreationFlowMessage_Create()
{
    return new BeginAccountCreationFlowMessage();
}
