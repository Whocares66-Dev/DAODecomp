// Candidate for 0x00720880 UploadScreenshotsMessage::Create.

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

class UploadScreenshotsMessage : public Messages::Message {
public:
    UploadScreenshotsMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x00720880
void * UploadScreenshotsMessage::Create()
{
    return new UploadScreenshotsMessage();
}
