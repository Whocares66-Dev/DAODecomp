// Candidate for 0x00720BD0 SelectNoneAllScreenshotsMessage::Clone.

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

class SelectNoneAllScreenshotsMessage : public Messages::Message {
public:
    SelectNoneAllScreenshotsMessage() {}
    SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x00720BD0
void* SelectNoneAllScreenshotsMessage::Clone()
{
    return new SelectNoneAllScreenshotsMessage(*this);
}
