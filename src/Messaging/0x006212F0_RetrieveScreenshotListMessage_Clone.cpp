// Candidate for 0x006212F0 RetrieveScreenshotListMessage::Clone.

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

class RetrieveScreenshotListMessage : public Messages::Message {
public:
    RetrieveScreenshotListMessage() {}
    RetrieveScreenshotListMessage(const RetrieveScreenshotListMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x006212F0
void * RetrieveScreenshotListMessage::Clone()
{
    return new RetrieveScreenshotListMessage(*this);
}
