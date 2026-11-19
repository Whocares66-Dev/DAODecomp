// Candidate for 0x00620EB0 LoadScreenshotInfoMessage::Create.

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message();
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
    LoadScreenshotInfoMessage() : Messages::Message() {
        unk4 = 0;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    int unk4;
};

// FUNCTION: 0x00620EB0
void* LoadScreenshotInfoMessage::Create()
{
    return new LoadScreenshotInfoMessage();
}
