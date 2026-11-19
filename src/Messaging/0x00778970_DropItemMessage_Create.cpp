// Candidate for 0x00778970 DropItemMessage::Create.

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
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
    DropItemMessage() { field4 = 0; }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    unsigned int field4;
};

// FUNCTION: 0x00778970
void* DropItemMessage::Create()
{
    DropItemMessage* p = new DropItemMessage();
    return p;
}
