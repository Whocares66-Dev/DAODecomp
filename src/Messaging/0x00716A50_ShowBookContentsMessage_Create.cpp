// Candidate for 0x00716A50 ShowBookContentsMessage::Create.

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

class ShowBookContentsMessage : public Messages::Message {
public:
    ShowBookContentsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00716A50
Messages::Message* ShowBookContentsMessage::Create()
{
    return new ShowBookContentsMessage();
}
