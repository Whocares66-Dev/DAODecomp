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

class AcceptTOSMessage : public Messages::Message {
public:
    AcceptTOSMessage() {}
    AcceptTOSMessage(const AcceptTOSMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x0061A500
void * AcceptTOSMessage::Clone()
{
    return new AcceptTOSMessage(*this);
}
