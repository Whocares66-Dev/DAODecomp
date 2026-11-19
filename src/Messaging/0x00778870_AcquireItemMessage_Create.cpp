void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message();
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
    AcquireItemMessage() : field_0x4(0) {}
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
    static void* Create();
};

// FUNCTION: 0x00778870
void* AcquireItemMessage::Create()
{
    return new AcquireItemMessage();
}
