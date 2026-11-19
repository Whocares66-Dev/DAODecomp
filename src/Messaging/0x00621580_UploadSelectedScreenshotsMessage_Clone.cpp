// Candidate for 0x00621580 UploadSelectedScreenshotsMessage::Clone.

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

class UploadSelectedScreenshotsMessage : public Messages::Message {
public:
    UploadSelectedScreenshotsMessage() {}
    UploadSelectedScreenshotsMessage(const UploadSelectedScreenshotsMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

void* operator_new(unsigned int size);

// FUNCTION: 0x00621580
void* UploadSelectedScreenshotsMessage::Clone()
{
    return new UploadSelectedScreenshotsMessage(*this);
}
