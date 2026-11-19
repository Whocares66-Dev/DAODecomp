// Candidate for 0x0077C8F0 AcquireItemMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class AcquireItemMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int field_0x4;
};

// FUNCTION: 0x0077C8F0
void* AcquireItemMessage::Clone()
{
    return new AcquireItemMessage(*this);
}
