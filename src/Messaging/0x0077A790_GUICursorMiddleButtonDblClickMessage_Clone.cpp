// Candidate for 0x0077A790 GUICursorMiddleButtonDblClickMessage::Clone.

void* operator_new(unsigned int size);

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
    Message(const Message& other);
};
}

class GUICursorMiddleButtonDblClickMessage : public Messages::Message {
public:
    GUICursorMiddleButtonDblClickMessage() {}
    GUICursorMiddleButtonDblClickMessage(const GUICursorMiddleButtonDblClickMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message * Create();
};

// FUNCTION: 0x0077A790
void * GUICursorMiddleButtonDblClickMessage::Clone()
{
    return new GUICursorMiddleButtonDblClickMessage(*this);
}
