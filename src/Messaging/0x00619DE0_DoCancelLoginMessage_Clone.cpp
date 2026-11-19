// Candidate for 0x00619DE0 DoCancelLoginMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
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

class DoCancelLoginMessage : public Messages::Message {
public:
    DoCancelLoginMessage(const DoCancelLoginMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00619DE0
void* DoCancelLoginMessage::Clone()
{
    return new DoCancelLoginMessage(*this);
}
