// Candidate for 0x00619960 CancelTOSMessage::Create.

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

class CancelTOSMessage : public Messages::Message {
public:
    CancelTOSMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x00619960
void * CancelTOSMessage::Create()
{
    return new CancelTOSMessage();
}
