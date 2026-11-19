// Candidate for 0x00716B10 HideBookFrontMessage::Create.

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

class HideBookFrontMessage : public Messages::Message {
public:
    HideBookFrontMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x00716B10
void * HideBookFrontMessage::Create()
{
    return new HideBookFrontMessage();
}
