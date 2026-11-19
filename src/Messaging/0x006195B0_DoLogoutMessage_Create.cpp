// Candidate for 0x006195B0 DoLogoutMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
    // sizeof = 0x4
};
}

class DoLogoutMessage : public Messages::Message {
public:
    DoLogoutMessage() {}
    static void * Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x006195B0
void * DoLogoutMessage::Create()
{
    return new DoLogoutMessage;
}
