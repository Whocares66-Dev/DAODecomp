// Candidate for 0x007EB060 CloseStoreMessage::Create.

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
};
}

class CloseStoreMessage : public Messages::Message {
public:
    CloseStoreMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x007EB060
void* CloseStoreMessage::Create()
{
    return new CloseStoreMessage();
}
