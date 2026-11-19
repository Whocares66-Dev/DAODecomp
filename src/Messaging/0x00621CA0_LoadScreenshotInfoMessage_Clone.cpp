// Candidate for 0x00621CA0 LoadScreenshotInfoMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class LoadScreenshotInfoMessage : public Messages::Message {
public:
    LoadScreenshotInfoMessage(const LoadScreenshotInfoMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x00621CA0
void* LoadScreenshotInfoMessage::Clone()
{
    return new LoadScreenshotInfoMessage(*this);
}
