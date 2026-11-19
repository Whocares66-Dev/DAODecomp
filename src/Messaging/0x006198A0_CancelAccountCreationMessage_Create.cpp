// Candidate for 0x006198A0 CancelAccountCreationMessage::Create.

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

class CancelAccountCreationMessage : public Messages::Message {
public:
    CancelAccountCreationMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x006198A0
void* CancelAccountCreationMessage::Create()
{
    return new CancelAccountCreationMessage();
}
