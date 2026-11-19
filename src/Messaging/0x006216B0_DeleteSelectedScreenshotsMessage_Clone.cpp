// Candidate for 0x006216B0 DeleteSelectedScreenshotsMessage::Clone.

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

class DeleteSelectedScreenshotsMessage : public Messages::Message {
public:
    DeleteSelectedScreenshotsMessage() {}
    DeleteSelectedScreenshotsMessage(const DeleteSelectedScreenshotsMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x006216B0
void* DeleteSelectedScreenshotsMessage::Clone()
{
    return new DeleteSelectedScreenshotsMessage(*this);
}
