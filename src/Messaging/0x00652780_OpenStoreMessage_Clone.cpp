// Candidate for 0x00652780 OpenStoreMessage::Clone.

#include <new>
void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
}

class OpenStoreMessage : public Messages::Message {
public:
    OpenStoreMessage(const OpenStoreMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00652780
void* OpenStoreMessage::Clone()
{
    return new OpenStoreMessage(*this);
}
