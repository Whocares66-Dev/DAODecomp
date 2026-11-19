// Candidate for 0x0061A170 CancelAccountCreationMessage::Clone.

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

// FUNCTION: 0x0061A170
void* CancelAccountCreationMessage::Clone()
{
    return new CancelAccountCreationMessage(*this);
}
