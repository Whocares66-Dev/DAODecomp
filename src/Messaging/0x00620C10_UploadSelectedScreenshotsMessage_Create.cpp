// Candidate for 0x00620C10 UploadSelectedScreenshotsMessage::Create.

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

class UploadSelectedScreenshotsMessage : public Messages::Message {
public:
    UploadSelectedScreenshotsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00620C10
Messages::Message* UploadSelectedScreenshotsMessage::Create()
{
    return new UploadSelectedScreenshotsMessage();
}
