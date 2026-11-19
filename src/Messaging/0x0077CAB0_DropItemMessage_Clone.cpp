// Candidate for 0x0077CAB0 DropItemMessage::Clone. Check: python tools/daocheck.py <this file>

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
class GameMessage : public Message {
public:
};
}

class DropItemMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    unsigned int field4;
};

void* operator_new(unsigned int size);

// FUNCTION: 0x0077CAB0
void * DropItemMessage::Clone()
{
    DropItemMessage* p = new DropItemMessage(*this);
    return p;
}
