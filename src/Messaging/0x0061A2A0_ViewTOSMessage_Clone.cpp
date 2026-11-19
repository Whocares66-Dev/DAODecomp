// Candidate for 0x0061A2A0 ViewTOSMessage::Clone.

void* operator_new(unsigned int size);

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

class ViewTOSMessage : public Messages::Message {
public:
    ViewTOSMessage() : Messages::Message() {}
    ViewTOSMessage(const ViewTOSMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0061A2A0
void * ViewTOSMessage::Clone()
{
    return new ViewTOSMessage(*this);
}
