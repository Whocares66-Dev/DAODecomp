// Candidate for 0x00620B30 RetrieveScreenshotListMessage::Create.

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

class RetrieveScreenshotListMessage : public Messages::Message {
public:
    RetrieveScreenshotListMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x00620B30
void * RetrieveScreenshotListMessage::Create()
{
    return new RetrieveScreenshotListMessage();
}
