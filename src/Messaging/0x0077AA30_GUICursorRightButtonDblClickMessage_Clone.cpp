namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class GUICursorRightButtonDblClickMessage : public Messages::Message {
public:
    GUICursorRightButtonDblClickMessage() {}
    GUICursorRightButtonDblClickMessage(const GUICursorRightButtonDblClickMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077AA30
void * GUICursorRightButtonDblClickMessage::Clone()
{
    return new GUICursorRightButtonDblClickMessage(*this);
}
