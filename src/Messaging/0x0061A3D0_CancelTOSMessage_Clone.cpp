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

class CancelTOSMessage : public Messages::Message {
public:
    CancelTOSMessage() {}
    CancelTOSMessage(const CancelTOSMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x0061A3D0
void * CancelTOSMessage::Clone()
{
    return new CancelTOSMessage(*this);
}
