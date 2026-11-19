// Candidate for 0x00720820 DeleteScreenshotsMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class DeleteScreenshotsMessage : public Messages::Message {
public:
    DeleteScreenshotsMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x00720820
Messages::Message* DeleteScreenshotsMessage::Create()
{
    return new DeleteScreenshotsMessage();
}
