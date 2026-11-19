// Candidate for 0x00716D30 ShowBookFrontMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ShowBookFrontMessage : public Messages::Message {
public:
    ShowBookFrontMessage(const ShowBookFrontMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00716D30
void * ShowBookFrontMessage::Clone()
{
    return new ShowBookFrontMessage(*this);
}
