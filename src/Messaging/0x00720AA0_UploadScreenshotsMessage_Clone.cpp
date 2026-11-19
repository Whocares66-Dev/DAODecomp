// Candidate for 0x00720AA0 UploadScreenshotsMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message() {}
    Message(const Message& other);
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
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x00720AA0
void * UploadScreenshotsMessage::Clone()
{
    return new UploadScreenshotsMessage(*this);
}
