// Candidate for 0x00716B70 HideBookBackMessage::Create.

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

class HideBookBackMessage : public Messages::Message {
public:
    HideBookBackMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00716B70
Messages::Message* HideBookBackMessage::Create()
{
    return new HideBookBackMessage();
}
