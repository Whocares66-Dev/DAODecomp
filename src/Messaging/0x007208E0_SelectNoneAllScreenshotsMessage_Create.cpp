// Candidate for 0x007208E0 SelectNoneAllScreenshotsMessage::Create.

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

class SelectNoneAllScreenshotsMessage : public Messages::Message {
public:
    SelectNoneAllScreenshotsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x007208E0
void* SelectNoneAllScreenshotsMessage::Create()
{
    return new SelectNoneAllScreenshotsMessage();
}
