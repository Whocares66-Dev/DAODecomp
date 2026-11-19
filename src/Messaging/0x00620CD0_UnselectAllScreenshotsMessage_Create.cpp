// Candidate for 0x00620CD0 UnselectAllScreenshotsMessage::Create.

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

class UnselectAllScreenshotsMessage : public Messages::Message {
public:
    UnselectAllScreenshotsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00620CD0
Messages::Message* UnselectAllScreenshotsMessage::Create()
{
    return new UnselectAllScreenshotsMessage();
}
