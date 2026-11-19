// Candidate for 0x00619B80 DoLoginMessage::Clone.

struct ClassInfo {
    int unk0;
    void* parent;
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

class DoLoginMessage : public Messages::Message {
public:
    DoLoginMessage() : Messages::Message() {}
    DoLoginMessage(const DoLoginMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00619B80
void* DoLoginMessage::Clone()
{
    return new DoLoginMessage(*this);
}
