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

class CursorMovedMessage : public Messages::Message {
public:
    CursorMovedMessage() {}
    CursorMovedMessage(const CursorMovedMessage& other) : Messages::Message(other) {}
    static Messages::Message * Create();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077A090
void * CursorMovedMessage::Clone()
{
    return new CursorMovedMessage(*this);
}
