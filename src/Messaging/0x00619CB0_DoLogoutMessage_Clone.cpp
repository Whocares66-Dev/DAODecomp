// Candidate for 0x00619CB0 DoLogoutMessage::Clone.

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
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
    DoLogoutMessage(const DoLogoutMessage& other) : Messages::Message(other) {}
    static void * Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00619CB0
void * DoLogoutMessage::Clone()
{
    DoLogoutMessage* p = new DoLogoutMessage(*this);
    return p;
}
