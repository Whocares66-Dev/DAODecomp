// Candidate for 0x00716C00 ShowBookContentsMessage::Clone.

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

class ShowBookContentsMessage : public Messages::Message {
public:
    ShowBookContentsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};

// FUNCTION: 0x00716C00
void* ShowBookContentsMessage::Clone()
{
    return new ShowBookContentsMessage(*this);
}
