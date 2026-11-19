// Candidate for 0x00607B70 UpdatePortraitMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
    // sizeof = 0x4
};
}

class UpdatePortraitMessage : public Messages::Message {
public:
    UpdatePortraitMessage() {}
    static void * Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00607B70
void * UpdatePortraitMessage::Create()
{
    return new UpdatePortraitMessage;
}
