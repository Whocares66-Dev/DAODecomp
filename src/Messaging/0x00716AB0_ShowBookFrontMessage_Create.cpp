// Candidate for 0x00716AB0 ShowBookFrontMessage::Create.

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
};
}

class ShowBookFrontMessage : public Messages::Message {
public:
    ShowBookFrontMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x00716AB0
void * ShowBookFrontMessage::Create()
{
    return new ShowBookFrontMessage();
}
