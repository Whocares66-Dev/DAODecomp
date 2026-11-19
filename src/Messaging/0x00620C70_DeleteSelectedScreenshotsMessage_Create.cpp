// Candidate for 0x00620C70 DeleteSelectedScreenshotsMessage::Create.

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

class DeleteSelectedScreenshotsMessage : public Messages::Message {
public:
    DeleteSelectedScreenshotsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x00620C70
void* DeleteSelectedScreenshotsMessage::Create()
{
    return new DeleteSelectedScreenshotsMessage();
}
