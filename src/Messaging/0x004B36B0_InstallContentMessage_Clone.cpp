// Candidate for 0x004B36B0 InstallContentMessage::Clone.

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
    Message(const Message& other);
    static int s_instanceCount;
};
}

class InstallContentMessage : public Messages::Message {
public:
    __forceinline InstallContentMessage(const InstallContentMessage& other) : Messages::Message(other) { flag4 = other.flag4; }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    unsigned char flag4;
};

// FUNCTION: 0x004B36B0
void * InstallContentMessage::Clone()
{
    return new InstallContentMessage(*this);
}
