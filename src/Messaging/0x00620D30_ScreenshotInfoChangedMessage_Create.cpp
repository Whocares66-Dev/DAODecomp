// Candidate for 0x00620D30 ScreenshotInfoChangedMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class ScreenshotInfoChangedMessage : public Messages::Message {
public:
    ScreenshotInfoChangedMessage() : unk4(0) {}
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x00620D30
void* ScreenshotInfoChangedMessage::Create()
{
    return new ScreenshotInfoChangedMessage();
}
